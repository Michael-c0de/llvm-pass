#ifndef LLVM_TUTORIAL_HELLOWORLD_H
#define LLVM_TUTORIAL_HELLOWORLD_H

#include "llvm/IR/PassManager.h"

class MyHelloWorldPass : public llvm::PassInfoMixin<MyHelloWorldPass> {
public:
    llvm::PreservedAnalyses run(llvm::Function &F,
                                llvm::FunctionAnalysisManager &AM);
    static bool isRequired() { return true; }
};

#endif