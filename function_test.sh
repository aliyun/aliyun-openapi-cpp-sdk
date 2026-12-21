#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
cmake -S . -B ft_build -DBUILD_FUNCTION_TESTS=ON -DBUILD_UNIT_TESTS=OFF
cmake --build ft_build --parallel 2 --target cdn_ft core_ft cs_ft ecs_ft nlp_ft rds_ft slb_ft vpc_ft
cd ft_build
ctest --verbose --no-tests=error
