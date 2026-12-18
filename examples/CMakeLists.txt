# Small standalone programs that use the library, e.g. later:
#   xor_mlp.cpp     (milestone 3: smallest possible end-to-end training run)
#   mnist_mlp.cpp   (milestone 3)
#   mnist_cnn.cpp   (milestone 4)
function(td_add_example name)
    add_executable(${name} ${name}.cpp)
    target_link_libraries(${name} PRIVATE tml::tml)
    td_set_warnings(${name})
endfunction()

td_add_example(build_info)
