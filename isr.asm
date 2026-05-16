bits 32
section .text

global isr_stub_14
global irq_stub_0
extern page_fault_handler
extern scheduler_tick

isr_stub_14:
    cli
    pushad
    push 14
    call page_fault_handler
    add esp, 4
    popad
    iretd

irq_stub_0:
    cli
    pushad
    call scheduler_tick
    popad
    iretd
