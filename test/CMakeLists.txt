# Add each executable in the test directory
add_executable(test_momentum_correction MomentumCorrectionTest.cxx)
add_executable(test_sagitta_correction SagittaCorrectionTest.cxx)
add_executable(test_weak_mode_correction WeakModeCorrectionTest.cxx)

# Link the executables with the Common library and ROOT
target_link_libraries(test_momentum_correction PRIVATE Common ROOT::Core ROOT::Hist)
target_link_libraries(test_sagitta_correction PRIVATE Common ROOT::Core ROOT::Hist)
target_link_libraries(test_weak_mode_correction PRIVATE Common ROOT::Core ROOT::Hist)

# Compile options
target_compile_options(test_momentum_correction PRIVATE -Werror -Wall -Wextra)
target_compile_options(test_sagitta_correction PRIVATE -Werror -Wall -Wextra)
target_compile_options(test_weak_mode_correction PRIVATE -Werror -Wall -Wextra)

# install
install(TARGETS test_momentum_correction test_sagitta_correction test_weak_mode_correction DESTINATION .)