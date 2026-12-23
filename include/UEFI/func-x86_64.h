#ifndef UEFI_FUNC_x86_64_H
#define UEFI_FUNC_x86_64_H

static inline void cpu_halt(void){
	__asm__ volatile ("hlt");
}

static inline void cpu_cli(void) {
    __asm__ volatile ("cli");
}

static inline void cpu_sti(void) {
    __asm__ volatile ("sti");
}

static inline unsigned char io_inb(unsigned short port) {
    unsigned char val;
    __asm__ volatile ("inb %1, %0" : "=a"(val) : "Nd"(port));
    return val;
}

static inline void io_outb(unsigned short port, unsigned char val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

#endif
