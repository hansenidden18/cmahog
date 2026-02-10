#!/bin/bash

cxl create-region -m -t ram  -d decoder0.0 -w 1 -g 4096 mem0

sleep 1

daxctl reconfigure-device --mode=devdax --force dax0.0

sleep 1

./cxl_warmup

sleep 1

daxctl reconfigure-device --mode=system-ram --force dax0.0
