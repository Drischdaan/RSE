function(rse_set_compiler_options TargetName)
  if(WIN32)
    target_compile_definitions(${TargetName} PRIVATE
      WIN32_LEAN_AND_MEAN
      NOMINMAX
    )
  endif()

  if(MSVC)
    target_compile_options(${TargetName} PRIVATE /W4 /utf-8 /fp:precise /GS)

    if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
      target_compile_options(${TargetName} PRIVATE
        /permissive-
        /Zc:preprocessor
        /Zc:__cplusplus
        /MP
      )
    endif()

    # Disable exceptions
    target_compile_options(${TargetName} PRIVATE /GR- /EHs-c-)
    target_compile_definitions(${TargetName} PRIVATE _HAS_EXCEPTIONS=0)

    # Treat warnings as errors
    target_compile_options(${TargetName} PRIVATE /WX)
  endif()
endfunction()