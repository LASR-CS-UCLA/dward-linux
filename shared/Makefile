.SUFFIXES: .c .o 

GCC = gcc

INCLUDE = -I../include/shared -I../configure
CFLAGS = -g -c -Wall $(INCLUDE)
COMPILE.c=$(GCC) $(CFLAGS) $(INCLUDE)

SRCS = hash.c

ALL:  hash.o

.c.o:
	$(COMPILE.c) $<

clean: FORCE
	$(RM) *.o 

FORCE:

depend:
	makedepend -- $(CFLAGS) -- $(SRCS) 
# DO NOT DELETE THIS LINE -- mkdep uses it.	

hash.o: ../include/shared/constants.h ../include/shared/hash.h
hash.o: /usr/include/stdio.h /usr/include/features.h /usr/include/sys/cdefs.h
hash.o: /usr/include/gnu/stubs.h
hash.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stddef.h
hash.o: /usr/include/bits/types.h /usr/include/libio.h
hash.o: /usr/include/_G_config.h /usr/include/wchar.h
hash.o: /usr/include/bits/wchar.h /usr/include/gconv.h
hash.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stdarg.h
hash.o: /usr/include/bits/stdio_lim.h /usr/include/string.h
hash.o: /usr/include/math.h /usr/include/bits/huge_val.h
hash.o: /usr/include/bits/mathdef.h /usr/include/bits/mathcalls.h
hash.o: /usr/include/stdlib.h /usr/include/limits.h
hash.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/limits.h
