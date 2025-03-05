include_directories(.)
add_library(Common MomentumCorrection SagittaCorrection WeakModeCorrection HistUtils)
target_link_libraries(Common PUBLIC ROOT::Core ROOT::Physics)
target_compile_options(Common PUBLIC -Werror -Wall -Wextra)

