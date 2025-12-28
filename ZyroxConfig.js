/**
 * @implements {ZyroxPlugin}
 */
class ZyroxPluginImpl {
    RunOnFunction(Name) {
        if (Name == "main") {
            z.log("Skipping main function obfuscation");
            return;
        }

        if (Name.startsWith("___siphash") || Name == "__decrypt_ctor") {
            z.RegisterPass(ObfuscationType.SimpleIndirectBranch, {
                PassIterations: 1,
                "SimpleIndirectBranch.Chance": 100,
            });
            return;
        }

        z.RegisterPass(ObfuscationType.BasicBlockSplitter, {
            PassIterations: 1,
            "BasicBlockSplitter.SplitBlockChance": 100,
            "BasicBlockSplitter.SplitBlockMinSize": 2,
            "BasicBlockSplitter.SplitBlockMaxSize": 5,
        });

        z.RegisterPass(ObfuscationType.MixedBooleanArithmetic, {
            PassIterations: 1,
        });

        z.RegisterPass(ObfuscationType.BasicBlockSplitter, {
            PassIterations: 1,
            "BasicBlockSplitter.SplitBlockChance": 60,
            "BasicBlockSplitter.SplitBlockMinSize": 5,
            "BasicBlockSplitter.SplitBlockMaxSize": 10,
        });

        z.RegisterPass(ObfuscationType.ControlFlowFlattening, {
            PassIterations: 2,
            "ControlFlowFlattening.UseFunctionResolverChance": 60,
            "ControlFlowFlattening.UseGlobalStateVariablesChance": 60,
            "ControlFlowFlattening.UseOpaqueTransformationChance": 40,
            "ControlFlowFlattening.UseGlobalVariableOpaquesChance": 80,
            "ControlFlowFlattening.UseSipHashedStateChance": 40,
            "ControlFlowFlattening.CloneSipHashChance": 80,
        });
    }

    OnString(Str) {
        z.log("str: " + Str);
        return z.Global;
    }

    Init() {
        z.AddMetaData("@zyrox::template");
    }
}

z.RegisterClass(new ZyroxPluginImpl());
