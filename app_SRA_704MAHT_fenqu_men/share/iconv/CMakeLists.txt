include_directories(
    .
    ${CMAKE_CURRENT_SOURCE_DIR}/../include/iconv
)

add_library(iconv STATIC
    lib/iconv.c
    libcharset/lib/localcharset.c
    )
