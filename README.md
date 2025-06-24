# Common

Repository for files common to the 8 TeV and 13 TeV analyses. 
It contains in particular the momentum correction classes, which can be used in a standalone way.

## Test executables
Executables are available to easily test the behaviour of the momentum correction classes.

```
# checkout the code
git clone ssh://git@gitlab.cern.ch:7999/atlas-physics/sm/wz/mw-lowmu/Common.git
cd Common

# setup the environment
setupATLAS
lsetup "views LCG_104c x86_64-el9-gcc13-opt"

# compile
source compile.sh 

# run the code
# ./test_momentum_correction <config.txt> <raw pt> <raw eta> <raw phi> [<vartype>] [<binsyst>] [<ptTrue>]
./test_momentum_correction test/MomentumCorrectionTest.config 45000 0.5 0.5
# ./test_sagitta_correction <config.txt> <raw pt> <raw eta> <raw phi> <charge> [<vartype>] [<binsyst>]
./test_sagitta_correction test/SagittaCorrectionTest.config 45000 0.5 0.5 -1
# ./test_weak_mode_correction <config.txt> <raw pt> <raw eta> <raw phi> [<mu mass>]
./test_weak_mode_correction test/WeakModeCorrectionTest.config 45000 0.5 0.5
```