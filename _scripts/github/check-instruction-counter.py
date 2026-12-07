#!/usr/bin/env python3

# This script checks that a process can read the CPU instruction counter, as the speed tests need it. Without the
# counter, each simulation of the speed tests stops with "Cannot open cycles counter", so the job checks it first.
#
# The kernel gives the counter with the system call perf_event_open. These can refuse it:
#    - the CPU: a virtual machine without a virtual performance monitoring unit
#    - the host: the sysctl kernel.perf_event_paranoid is larger than 2
#    - the container: its seccomp profile does not permit perf_event_open
# See doc/speed_tests.md of opp_repl.

import ctypes
import os
import struct
import sys

PERF_EVENT_OPEN = 298  # x86-64
PERF_TYPE_HARDWARE = 0
PERF_COUNT_HW_INSTRUCTIONS = 1
EXCLUDE_KERNEL_AND_HYPERVISOR = 1 << 5 | 1 << 6
ATTR_SIZE = 128

attr = bytearray(ATTR_SIZE)
struct.pack_into("IIQ", attr, 0, PERF_TYPE_HARDWARE, ATTR_SIZE, PERF_COUNT_HW_INSTRUCTIONS)
struct.pack_into("Q", attr, 40, EXCLUDE_KERNEL_AND_HYPERVISOR)
libc = ctypes.CDLL(None, use_errno=True)
# this process, on each CPU, with no group and no flags
fd = libc.syscall(PERF_EVENT_OPEN, (ctypes.c_char * ATTR_SIZE).from_buffer(attr), 0, -1, -1, 0)
if fd < 0:
    with open("/proc/sys/kernel/perf_event_paranoid") as file:
        paranoid = file.read().strip()
    sys.exit(f"error: the CPU instruction counter is not available: {os.strerror(ctypes.get_errno())} (kernel.perf_event_paranoid is {paranoid})")
count, = struct.unpack("Q", os.read(fd, 8))
if count == 0:
    sys.exit("error: the CPU instruction counter does not count")
print(f"The CPU instruction counter works: {count} instructions.")
