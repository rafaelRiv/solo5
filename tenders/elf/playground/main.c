#include "solo5.h"

const char hello_world[] = "Hello World!\n";

int solo5_app_main(const struct solo5_start_info *si) {
  solo5_console_write(hello_world, sizeof(hello_world));
  return (0);
}
