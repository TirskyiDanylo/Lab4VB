# Lab 4: Linux Kernel Module (`hello.ko`)

Модуль ядра Linux для архитектуры ARMv7 (BeagleBone Black / QEMU), реализующий:
* параметр `count` (`uint`, по умолчанию `1`) с описанием и правами `0444` в `/sys/module/hello/parameters/count`;
* валидацию входного значения (`pr_warn` при `0` или `5..10`, возврат `-EINVAL` при `> 10`);
* сохранение временных меток `ktime_get()` в двусвязном списке ядра (`struct list_head`, `kmalloc` / `kfree`) с выводом времени в наносекундах при выгрузке модуля (`rmmod`).
