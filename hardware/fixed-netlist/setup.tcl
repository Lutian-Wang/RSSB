set LIB_DB $::env(NANGATE_DB)
set target_library [list $LIB_DB]
set link_library [concat "*" $target_library]
