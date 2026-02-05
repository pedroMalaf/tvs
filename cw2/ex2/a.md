### Exercise 2

**a) List and explain the sequence of calls performed by the program in x86-64/prog.s**

----
We noted that there's an assembly program invoking system calls via syscall and here's what we got from it:

- On the .rodata section we have the string /etc/os-release \0 ISEL, based on the ascii table (https://www.ascii-code.com/)

- On the .start section we have 5 sycalls and we based it's names in the following website: https://chromium.googlesource.com/chromiumos/docs/+/master/constants/syscalls.md#x86_64-64_bit 

Lets start with the first one:

- First, with the movq instruction, we define on rdi(1st arg) and, based on the lynux_syscall lib, we know that AT_FDCWD is defined at -100, so basicly we tell the kernel to use the actual diretory as base path(https://man7.org/linux/man-pages/man2/openat2.2.html)
Then, we proceed to store the string that was on data in the 2nd arg and, with the xor, we tell the program that flags=0 meaning its a readonly.
Finally, we have a movq that uses 257, that we know, based on chromium website, we know that 257 means "openAt", so we can assume that the final call will be openat(dirfd = -100, filename = "/etc/os-release", flags = 0);

- Moving on, before the second syscall, we set the first argument as the file descriptor(what openat() function returns),then we set the second on as zero and finally we set the third argument to 2, meaning the whence value is going to be SEEK_END(man7.org/linux/man-pages/man2/lseek.2.html). We also know that 8 means lseek, se we can assume that the final call will be lseek(fd,0,SEEK_END)


- Afterwards, we store the result that the lseek functon returns in r14 and we set the first argument to 0, storing in the second argument the file size that was returned in lseek and in the third argument the value 1. Now, we set in the 4th argumetn the value 2 and the file descriptor in the 5th arguent. Finally,we set r9 to 0 and we make the syscall number 9, meaning its going to be a mmap(the memory address that the archive has been mapped)

- The fourth syscall has a similar logic to the previous ones, setting arguments and making a final write system call, we assume that the final call is going to be write(fd=1,*buf= mmap result, count =archive size)

- Finally, on the last system call we simply exit the program setting the error code as 0 (errorless) and we basicly tell the kernell to end the programm wit success

Resuming :
First, the programm opens etc/os-release, gets it's size, maps the archive in memory and shows the content.
