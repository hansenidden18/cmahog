## Usefull hacks to control emulated CXL-SSD in runtime

* `cxl read-labels` command calls `get_lsa` function in `hw/femu/cxlssd.c`
* By utilizing this, you can control device configurations
* for example, you can cache (or evict) specific ratio of pages into the buffer
```sh
# This action must be performed with `skip_ftl=1` in run-cxlssd.sh 

# pin all pages into the buffer
cxl read-labels mem0 -s 90 -O 0

# pin 99.9% of pages into the buffer
cxl read-labels mem0 -s 90 -O 999

# evict all pages from the buffer
cxl read-labels mem0 -s 80 -O 0
```

* refer or modify `hw/femu/cxlssd.c` for other actions.
```c
/* part of hw/femu/cxlssd.c */

case 90:
    printf("\nSET direct flags. ratio: %ld\n", offset);
    femu_kvm_set_spte_by_cxl_mmio_rate(n, offset);
    break;
case 80:
    femu_kvm_reset_spte_by_cxl_mmio_rate(n, size%10);
    printf("RESET mmio flags. ratio: %ld:%ld, time: %ld\n", size%10,10-size%10, time);
    break;

```