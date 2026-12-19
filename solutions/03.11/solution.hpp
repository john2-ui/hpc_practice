#pragma once
#include "experiment.hpp"

U resident() {
  mach_task_basic_info_data_t t{};
  mach_msg_type_number_t n = MACH_TASK_BASIC_INFO_COUNT;
  valid(task_info(mach_task_self(), MACH_TASK_BASIC_INFO, (task_info_t)&t, &n) == KERN_SUCCESS);
  return t.resident_size;
}
