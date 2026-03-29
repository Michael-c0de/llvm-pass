#include "HelloWorld.h"

#include "llvm/ADT/SmallVector.h"
#include "llvm/Analysis/AliasAnalysis.h"
#include "llvm/Analysis/MemoryLocation.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/Instructions.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Passes/PassPlugin.h"
#include "llvm/Support/raw_ostream.h"

using namespace llvm;

namespace {

static const char *aliasResultToString(AliasResult AR) {
    switch (AR) {
        case AliasResult::NoAlias:
            return "NoAlias";
        case AliasResult::MayAlias:
            return "MayAlias";
        case AliasResult::PartialAlias:
            return "PartialAlias";
        case AliasResult::MustAlias:
            return "MustAlias";
    }
    return "UnknownAliasResult";
}

static Value *normalizePointer(Value *Ptr) {
    // TODO: 这里只做最基础的 pointer cast 规约。
    // TODO: 后续可补 getUnderlyingObject / GEP base / field-sensitive 处理。
    return Ptr->stripPointerCasts();
}

} // namespace

PreservedAnalyses MyHelloWorldPass::run(Function &F, FunctionAnalysisManager &AM) {
    errs() << "========================================\n";
    errs() << "Function: " << F.getName() << "\n";

    AAResults &AA = AM.getResult<AAManager>(F);

    SmallVector<StoreInst *, 16> Stores;
    SmallVector<LoadInst *, 16> Loads;

    for (BasicBlock &BB : F) {
        errs() << "  BasicBlock: ";
        if (BB.hasName())
            errs() << BB.getName();
        else
            errs() << "(anonymous)";
        errs() << "\n";

        for (Instruction &I : BB) {
            errs() << "    ";
            I.print(errs());
            errs() << "\n";

            if (!I.getType()->isVoidTy()) {
                errs() << "      SSA Def: ";
                I.printAsOperand(errs(), false);
                errs() << "\n";
            }

            for (Use &U : I.operands()) {
                Value *V = U.get();
                errs() << "      SSA Use: ";
                V->printAsOperand(errs(), false);
                errs() << "\n";
            }

            if (auto *SI = dyn_cast<StoreInst>(&I)) {
                Value *Ptr = normalizePointer(SI->getPointerOperand());
                Value *Val = SI->getValueOperand();

                errs() << "      Memory Def Ptr: ";
                Ptr->printAsOperand(errs(), false);
                errs() << "\n";

                errs() << "      Stored Value: ";
                Val->printAsOperand(errs(), false);
                errs() << "\n";

                Stores.push_back(SI);
            }

            if (auto *LI = dyn_cast<LoadInst>(&I)) {
                Value *Ptr = normalizePointer(LI->getPointerOperand());

                errs() << "      Memory Use Ptr: ";
                Ptr->printAsOperand(errs(), false);
                errs() << "\n";

                Loads.push_back(LI);
            }

            errs() << "\n";
        }
    }

    errs() << "  ===== Alias-based Memory Def-Use =====\n";

    for (StoreInst *SI : Stores) {
        Value *StorePtr = normalizePointer(SI->getPointerOperand());
        MemoryLocation StoreLoc = MemoryLocation::get(SI);

        for (LoadInst *LI : Loads) {
            Value *LoadPtr = normalizePointer(LI->getPointerOperand());
            MemoryLocation LoadLoc = MemoryLocation::get(LI);

            AliasResult AR = AA.alias(StoreLoc, LoadLoc);

            errs() << "    [AA Query] ";
            SI->print(errs());
            errs() << "  ==>  ";
            LI->print(errs());
            errs() << "\n";

            errs() << "      StorePtr: ";
            StorePtr->printAsOperand(errs(), false);
            errs() << "\n";

            errs() << "      LoadPtr : ";
            LoadPtr->printAsOperand(errs(), false);
            errs() << "\n";

            errs() << "      AliasResult = " << aliasResultToString(AR) << "\n";

            if (AR != AliasResult::NoAlias) {
                errs() << "      Candidate Memory Def-Use Edge (RAW):\n";
                errs() << "        DEF  ";
                SI->print(errs());
                errs() << "\n";
                errs() << "        USE  ";
                LI->print(errs());
                errs() << "\n";
            }

            // TODO: 当前只要不是 NoAlias 就连边，误报会偏多。
            // TODO: 后续区分 MustAlias / PartialAlias / MayAlias 的置信度。

            // TODO: 当前没有控制流过滤，仍是 store × load 的笛卡尔积。
            // TODO: 后续加入 DominatorTree、MemorySSA、reaching-def 约束。

            // TODO: 当前未处理 clobber/kill：
            // TODO: 若中间有其他 store 覆盖同一内存，则旧 store 不应直连该 load。

            // TODO: 当前只处理 RAW(store->load)。
            // TODO: 后续可扩展 WAW / WAR / call-modref。
        }
    }

    return PreservedAnalyses::all();
}

extern "C" LLVM_ATTRIBUTE_WEAK PassPluginLibraryInfo llvmGetPassPluginInfo() {
    return {
        LLVM_PLUGIN_API_VERSION,
        "MyHelloWorld",
        "v0.1",
        [](PassBuilder &PB) {
            PB.registerPipelineParsingCallback(
                [](StringRef Name, FunctionPassManager &FPM,
                   ArrayRef<PassBuilder::PipelineElement>) {
                    if (Name == "my-hello-world") {
                        FPM.addPass(MyHelloWorldPass());
                        return true;
                    }
                    return false;
                });
        }
    };
}