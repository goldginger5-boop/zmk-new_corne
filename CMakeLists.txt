# Custom code for this keyboard (built into the ZMK app)
target_sources_ifdef(CONFIG_EYELASH_BT_NAME_SUFFIX app PRIVATE src/bt_name_suffix.c)
