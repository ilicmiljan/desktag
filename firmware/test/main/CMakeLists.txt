idf_component_register(
  SRCS "test_main.cpp" "test_languages.cpp"
  PRIV_REQUIRES tag_graphics tag_localization tag_screens esp_psram unity
  WHOLE_ARCHIVE)
