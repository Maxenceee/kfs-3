; ==============================================================================
; File: kernel.asm
; Description: Kernel entry point for x86 32-bit Higher Half initialization
; ==============================================================================

[bits 32]

%define MBOOT_PAGE_ALIGN (1 << 0)
%define MBOOT_MEM_INFO   (1 << 1)
%define MBOOT_USE_GFX    (0 << 2)

%define MBOOT_MAGIC      0x1BADB002
%define MBOOT_FLAGS      (MBOOT_PAGE_ALIGN | MBOOT_MEM_INFO | MBOOT_USE_GFX)
%define MBOOT_CHECKSUM   -(MBOOT_MAGIC + MBOOT_FLAGS)

%define STACK_SIZE       (128 * 1024)   ; 128 KiB
%define KERNEL_VIRT_BASE 0xC0000000

global _start
global kstack_top
global initial_page_dir

extern gdt_setup
extern idt_setup
extern kmain

section .multiboot
align 4
    dd MBOOT_MAGIC
    dd MBOOT_FLAGS
    dd MBOOT_CHECKSUM
    dd 0, 0, 0, 0, 0

    dd 0
    dd 800
    dd 600
    dd 32

section .bss
align 16
kstack_bottom:
    resb STACK_SIZE
kstack_top:

section .data
align 4096
initial_page_dir:
    dd 10000011b
    times 768 - 1 dd 0

    ; Higher Half mapping (0xC0000000 -> 0x00000000)
    dd (0 << 22) | 10000011b
    dd (1 << 22) | 10000011b
    dd (2 << 22) | 10000011b
    dd (3 << 22) | 10000011b
    times 256 - 4 dd 0

section .boot

_start:
    ; 1. Load initial page directory physical address into CR3
    mov ecx, (initial_page_dir - KERNEL_VIRT_BASE)
    mov cr3, ecx

    ; Enable PSE (Page Size Extension - 4 MB Pages)
    mov ecx, cr4
    or ecx, 0x10
    mov cr4, ecx

    ; Enable Paging bit in CR0
    mov ecx, cr0
    or ecx, 0x80000000
    mov cr0, ecx

    ; 2. Jump to the Higher Half virtual memory space
    jmp .higher_half

section .text

.higher_half:
    cli                         ; Ensure interrupts are disabled during setup

    ; Set up the kernel stack pointer
    mov esp, kstack_top
    xor ebp, ebp                ; Clear base pointer to terminate GDB stack trace

    ; Pass Multiboot info structure pointer (EBX) as first argument to kmain
    push ebx
	push eax

    ; Initialize Segmentation and Interrupts
    call gdt_setup
    call idt_setup

    ; Execute the main C kernel function
    call kmain

    ; Infinite loop fallback if kmain unexpectedly returns
.hang:
    hlt
    jmp .hang
