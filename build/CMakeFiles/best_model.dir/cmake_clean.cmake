file(REMOVE_RECURSE
  "BUILD_MODEL/Expression_Kernels.c"
  "BUILD_MODEL/Genbest"
  "BUILD_MODEL/best.json"
  "BUILD_MODEL/best.onnx"
  "BUILD_MODEL/bestKernels.c"
  "BUILD_MODEL/bestKernels.h"
  "BUILD_MODEL/bestModel.c"
  "BUILD_MODEL/nntool_script_resolved"
  "CMakeFiles/best_model"
)

# Per-language clean rules from dependency scanning.
foreach(lang )
  include(CMakeFiles/best_model.dir/cmake_clean_${lang}.cmake OPTIONAL)
endforeach()
