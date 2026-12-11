function(register_algorithms target entry)
  set_property(GLOBAL APPEND PROPERTY ALGORITHMS "${target}:${entry}")
endfunction()

function(target_link_algorithms target)
  get_property(items GLOBAL PROPERTY ALGORITHMS)
  set(extern_declarations "")
  set(calls "")
  list(LENGTH items items_len)
  if(items_len GREATER 0)
    string(APPEND calls "\n")
  endif()
  foreach(item IN LISTS items)
    string(REPLACE ":" ";" parts "${item}")
    list(GET parts 0 algorithm_lib)
    list(GET parts 1 entry)
    string(APPEND extern_declarations "extern \"C\" void ${entry}(api::Registry&);\n")
    string(APPEND calls "  ${entry}(registry);\n")
    target_link_libraries("${target}" PRIVATE "${algorithm_lib}")
  endforeach()

  set(out "${CMAKE_CURRENT_BINARY_DIR}/gen/algorithms.cc")
  configure_file(
    "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/src/algorithms.cc.in"
    "${out}"
    @ONLY
  )
  target_sources("${target}" PRIVATE "${out}")
endfunction()
