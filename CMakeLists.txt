# Standard Zephyr/nRF Connect SDK application CMake file.
# This is what `west build` looks for.

cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(nrf_ci_blinky)

target_sources(app PRIVATE
	src/main.c
	src/blink.c
)
