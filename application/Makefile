.SUFFIXES: .c .o

GCC = gcc
 
INCLUDE = -I../configure -I../include/kernel -I../include/shared \
	-I../include/application 

CFLAGS = -g -c -Wall $(INCLUDE)
COMPILE.c=$(GCC) $(CFLAGS) $(INCLUDE)

SRCS = classifier.c conn_stats.c flow_stats.c rl_stats.c main.c process.c rate_limit.c \
	 dward_ioctl.c get_packet_info.c 
OBJS = $(SRCS:.c=.o)

ALL:	$(OBJS) 

.c.o:
	$(COMPILE.c) $<

clean: FORCE
	$(RM) *.o 

FORCE:

depend:
	makedepend -- $(CFLAGS) -- $(SRCS) 
# DO NOT DELETE THIS LINE -- mkdep uses it.	

classifier.o: /usr/include/sys/socket.h /usr/include/features.h
classifier.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
classifier.o: /usr/include/sys/uio.h /usr/include/sys/types.h
classifier.o: /usr/include/bits/types.h
classifier.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stddef.h
classifier.o: /usr/include/time.h /usr/include/bits/uio.h
classifier.o: /usr/include/bits/socket.h /usr/include/limits.h
classifier.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/limits.h
classifier.o: /usr/include/bits/sockaddr.h /usr/include/asm/socket.h
classifier.o: /usr/include/asm/sockios.h /usr/include/netinet/in.h
classifier.o: /usr/include/stdint.h /usr/include/bits/wchar.h
classifier.o: /usr/include/bits/wordsize.h /usr/include/bits/in.h
classifier.o: /usr/include/endian.h /usr/include/bits/endian.h
classifier.o: /usr/include/bits/byteswap.h /usr/include/arpa/inet.h
classifier.o: /usr/include/stdio.h /usr/include/libio.h
classifier.o: /usr/include/_G_config.h /usr/include/wchar.h
classifier.o: /usr/include/gconv.h
classifier.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stdarg.h
classifier.o: /usr/include/bits/stdio_lim.h /usr/include/sys/timex.h
classifier.o: /usr/include/sys/time.h /usr/include/bits/time.h
classifier.o: /usr/include/sys/select.h /usr/include/bits/select.h
classifier.o: /usr/include/bits/sigset.h /usr/include/sys/timeb.h
classifier.o: /usr/include/string.h /usr/include/stdlib.h /usr/include/math.h
classifier.o: /usr/include/bits/huge_val.h /usr/include/bits/mathdef.h
classifier.o: /usr/include/bits/mathcalls.h
classifier.o: ../include/application/flow_stats.h
classifier.o: ../include/shared/constants.h
classifier.o: ../include/application/classifier.h ../include/shared/hash.h
classifier.o: ../configure/dward.config ../include/application/rl_stats.h
classifier.o: ../include/application/conn_stats.h ../include/kernel/dward.h
conn_stats.o: /usr/include/stdio.h /usr/include/features.h
conn_stats.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
conn_stats.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stddef.h
conn_stats.o: /usr/include/bits/types.h /usr/include/libio.h
conn_stats.o: /usr/include/_G_config.h /usr/include/wchar.h
conn_stats.o: /usr/include/bits/wchar.h /usr/include/gconv.h
conn_stats.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stdarg.h
conn_stats.o: /usr/include/bits/stdio_lim.h /usr/include/pthread.h
conn_stats.o: /usr/include/sched.h /usr/include/time.h
conn_stats.o: /usr/include/bits/sched.h /usr/include/signal.h
conn_stats.o: /usr/include/bits/sigset.h /usr/include/bits/pthreadtypes.h
conn_stats.o: /usr/include/bits/initspin.h /usr/include/bits/sigthread.h
conn_stats.o: /usr/include/sys/socket.h /usr/include/sys/uio.h
conn_stats.o: /usr/include/sys/types.h /usr/include/bits/uio.h
conn_stats.o: /usr/include/bits/socket.h /usr/include/limits.h
conn_stats.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/limits.h
conn_stats.o: /usr/include/bits/sockaddr.h /usr/include/asm/socket.h
conn_stats.o: /usr/include/asm/sockios.h /usr/include/netinet/in.h
conn_stats.o: /usr/include/stdint.h /usr/include/bits/wordsize.h
conn_stats.o: /usr/include/bits/in.h /usr/include/endian.h
conn_stats.o: /usr/include/bits/endian.h /usr/include/bits/byteswap.h
conn_stats.o: /usr/include/arpa/inet.h /usr/include/unistd.h
conn_stats.o: /usr/include/bits/posix_opt.h /usr/include/bits/confname.h
conn_stats.o: /usr/include/sys/timex.h /usr/include/sys/time.h
conn_stats.o: /usr/include/bits/time.h /usr/include/sys/select.h
conn_stats.o: /usr/include/bits/select.h /usr/include/sys/timeb.h
conn_stats.o: /usr/include/stdlib.h /usr/include/string.h
conn_stats.o: ../include/shared/hash.h ../include/shared/constants.h
conn_stats.o: ../include/application/conn_stats.h
conn_stats.o: ../include/application/flow_stats.h
conn_stats.o: ../include/application/classifier.h ../configure/dward.config
conn_stats.o: ../include/kernel/dward.h
flow_stats.o: /usr/include/stdio.h /usr/include/features.h
flow_stats.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
flow_stats.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stddef.h
flow_stats.o: /usr/include/bits/types.h /usr/include/libio.h
flow_stats.o: /usr/include/_G_config.h /usr/include/wchar.h
flow_stats.o: /usr/include/bits/wchar.h /usr/include/gconv.h
flow_stats.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stdarg.h
flow_stats.o: /usr/include/bits/stdio_lim.h /usr/include/pthread.h
flow_stats.o: /usr/include/sched.h /usr/include/time.h
flow_stats.o: /usr/include/bits/sched.h /usr/include/signal.h
flow_stats.o: /usr/include/bits/sigset.h /usr/include/bits/pthreadtypes.h
flow_stats.o: /usr/include/bits/initspin.h /usr/include/bits/sigthread.h
flow_stats.o: /usr/include/sys/socket.h /usr/include/sys/uio.h
flow_stats.o: /usr/include/sys/types.h /usr/include/bits/uio.h
flow_stats.o: /usr/include/bits/socket.h /usr/include/limits.h
flow_stats.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/limits.h
flow_stats.o: /usr/include/bits/sockaddr.h /usr/include/asm/socket.h
flow_stats.o: /usr/include/asm/sockios.h /usr/include/netinet/in.h
flow_stats.o: /usr/include/stdint.h /usr/include/bits/wordsize.h
flow_stats.o: /usr/include/bits/in.h /usr/include/endian.h
flow_stats.o: /usr/include/bits/endian.h /usr/include/bits/byteswap.h
flow_stats.o: /usr/include/arpa/inet.h /usr/include/unistd.h
flow_stats.o: /usr/include/bits/posix_opt.h /usr/include/bits/confname.h
flow_stats.o: /usr/include/sys/timex.h /usr/include/sys/time.h
flow_stats.o: /usr/include/bits/time.h /usr/include/sys/select.h
flow_stats.o: /usr/include/bits/select.h /usr/include/sys/timeb.h
flow_stats.o: /usr/include/stdlib.h /usr/include/math.h
flow_stats.o: /usr/include/bits/huge_val.h /usr/include/bits/mathdef.h
flow_stats.o: /usr/include/bits/mathcalls.h ../include/shared/hash.h
flow_stats.o: ../include/shared/constants.h
flow_stats.o: ../include/application/flow_stats.h
flow_stats.o: ../include/application/classifier.h ../configure/dward.config
flow_stats.o: ../include/application/rl_stats.h
flow_stats.o: ../include/application/conn_stats.h ../include/kernel/dward.h
rl_stats.o: /usr/include/time.h /usr/include/bits/types.h
rl_stats.o: /usr/include/features.h /usr/include/sys/cdefs.h
rl_stats.o: /usr/include/gnu/stubs.h
rl_stats.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stddef.h
rl_stats.o: /usr/include/sys/socket.h /usr/include/sys/uio.h
rl_stats.o: /usr/include/sys/types.h /usr/include/bits/uio.h
rl_stats.o: /usr/include/bits/socket.h /usr/include/limits.h
rl_stats.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/limits.h
rl_stats.o: /usr/include/bits/sockaddr.h /usr/include/asm/socket.h
rl_stats.o: /usr/include/asm/sockios.h /usr/include/netinet/in.h
rl_stats.o: /usr/include/stdint.h /usr/include/bits/wchar.h
rl_stats.o: /usr/include/bits/wordsize.h /usr/include/bits/in.h
rl_stats.o: /usr/include/endian.h /usr/include/bits/endian.h
rl_stats.o: /usr/include/bits/byteswap.h /usr/include/arpa/inet.h
rl_stats.o: /usr/include/pthread.h /usr/include/sched.h
rl_stats.o: /usr/include/bits/sched.h /usr/include/signal.h
rl_stats.o: /usr/include/bits/sigset.h /usr/include/bits/pthreadtypes.h
rl_stats.o: /usr/include/bits/initspin.h /usr/include/bits/sigthread.h
rl_stats.o: /usr/include/stdio.h /usr/include/libio.h
rl_stats.o: /usr/include/_G_config.h /usr/include/wchar.h
rl_stats.o: /usr/include/gconv.h
rl_stats.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stdarg.h
rl_stats.o: /usr/include/bits/stdio_lim.h /usr/include/stdlib.h
rl_stats.o: /usr/include/unistd.h /usr/include/bits/posix_opt.h
rl_stats.o: /usr/include/bits/confname.h ../include/shared/hash.h
rl_stats.o: ../include/application/rl_stats.h ../include/shared/constants.h
rl_stats.o: ../configure/dward.config ../include/kernel/dward.h
main.o: /usr/include/time.h /usr/include/bits/types.h /usr/include/features.h
main.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
main.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stddef.h
main.o: /usr/include/stdlib.h /usr/include/stdio.h /usr/include/libio.h
main.o: /usr/include/_G_config.h /usr/include/wchar.h
main.o: /usr/include/bits/wchar.h /usr/include/gconv.h
main.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stdarg.h
main.o: /usr/include/bits/stdio_lim.h /usr/include/string.h
main.o: /usr/include/sys/types.h /usr/include/unistd.h
main.o: /usr/include/bits/posix_opt.h /usr/include/bits/confname.h
main.o: /usr/include/signal.h /usr/include/bits/sigset.h
main.o: /usr/include/pthread.h /usr/include/sched.h /usr/include/bits/sched.h
main.o: /usr/include/bits/pthreadtypes.h /usr/include/bits/initspin.h
main.o: /usr/include/bits/sigthread.h /usr/include/sys/socket.h
main.o: /usr/include/sys/uio.h /usr/include/bits/uio.h
main.o: /usr/include/bits/socket.h /usr/include/limits.h
main.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/limits.h
main.o: /usr/include/bits/sockaddr.h /usr/include/asm/socket.h
main.o: /usr/include/asm/sockios.h /usr/include/netinet/in.h
main.o: /usr/include/stdint.h /usr/include/bits/wordsize.h
main.o: /usr/include/bits/in.h /usr/include/endian.h
main.o: /usr/include/bits/endian.h /usr/include/bits/byteswap.h
main.o: /usr/include/arpa/inet.h /usr/include/sys/stat.h
main.o: /usr/include/bits/stat.h /usr/include/fcntl.h
main.o: /usr/include/bits/fcntl.h /usr/include/linux/types.h
main.o: /usr/include/linux/posix_types.h /usr/include/linux/stddef.h
main.o: /usr/include/asm/posix_types.h /usr/include/asm/types.h
main.o: ../include/application/flow_stats.h ../include/shared/constants.h
main.o: ../include/application/classifier.h ../include/shared/hash.h
main.o: ../configure/dward.config ../include/application/conn_stats.h
main.o: ../include/application/rl_stats.h ../include/application/process.h
main.o: ../include/kernel/dward.h ../include/application/gui.h
main.o: ../include/shared/functions.h
process.o: /usr/include/time.h /usr/include/bits/types.h
process.o: /usr/include/features.h /usr/include/sys/cdefs.h
process.o: /usr/include/gnu/stubs.h
process.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stddef.h
process.o: /usr/include/pthread.h /usr/include/sched.h
process.o: /usr/include/bits/sched.h /usr/include/signal.h
process.o: /usr/include/bits/sigset.h /usr/include/bits/pthreadtypes.h
process.o: /usr/include/bits/initspin.h /usr/include/bits/sigthread.h
process.o: /usr/include/sys/socket.h /usr/include/sys/uio.h
process.o: /usr/include/sys/types.h /usr/include/bits/uio.h
process.o: /usr/include/bits/socket.h /usr/include/limits.h
process.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/limits.h
process.o: /usr/include/bits/sockaddr.h /usr/include/asm/socket.h
process.o: /usr/include/asm/sockios.h /usr/include/netinet/in.h
process.o: /usr/include/stdint.h /usr/include/bits/wchar.h
process.o: /usr/include/bits/wordsize.h /usr/include/bits/in.h
process.o: /usr/include/endian.h /usr/include/bits/endian.h
process.o: /usr/include/bits/byteswap.h /usr/include/arpa/inet.h
process.o: /usr/include/sys/timex.h /usr/include/sys/time.h
process.o: /usr/include/bits/time.h /usr/include/sys/select.h
process.o: /usr/include/bits/select.h /usr/include/sys/timeb.h
process.o: /usr/include/stdio.h /usr/include/libio.h /usr/include/_G_config.h
process.o: /usr/include/wchar.h /usr/include/gconv.h
process.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stdarg.h
process.o: /usr/include/bits/stdio_lim.h /usr/include/stdlib.h
process.o: /usr/include/unistd.h /usr/include/bits/posix_opt.h
process.o: /usr/include/bits/confname.h ../include/application/flow_stats.h
process.o: ../include/shared/constants.h ../include/application/classifier.h
process.o: ../include/shared/hash.h ../configure/dward.config
process.o: ../include/application/conn_stats.h
process.o: ../include/application/rate_limit.h
process.o: ../include/application/process.h
rate_limit.o: /usr/include/stdio.h /usr/include/features.h
rate_limit.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
rate_limit.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stddef.h
rate_limit.o: /usr/include/bits/types.h /usr/include/libio.h
rate_limit.o: /usr/include/_G_config.h /usr/include/wchar.h
rate_limit.o: /usr/include/bits/wchar.h /usr/include/gconv.h
rate_limit.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stdarg.h
rate_limit.o: /usr/include/bits/stdio_lim.h /usr/include/stdlib.h
rate_limit.o: /usr/include/sys/timex.h /usr/include/sys/time.h
rate_limit.o: /usr/include/time.h /usr/include/bits/time.h
rate_limit.o: /usr/include/sys/select.h /usr/include/bits/select.h
rate_limit.o: /usr/include/bits/sigset.h /usr/include/sys/timeb.h
rate_limit.o: /usr/include/unistd.h /usr/include/bits/posix_opt.h
rate_limit.o: /usr/include/bits/confname.h /usr/include/sys/socket.h
rate_limit.o: /usr/include/sys/uio.h /usr/include/sys/types.h
rate_limit.o: /usr/include/bits/uio.h /usr/include/bits/socket.h
rate_limit.o: /usr/include/limits.h
rate_limit.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/limits.h
rate_limit.o: /usr/include/bits/sockaddr.h /usr/include/asm/socket.h
rate_limit.o: /usr/include/asm/sockios.h /usr/include/netinet/in.h
rate_limit.o: /usr/include/stdint.h /usr/include/bits/wordsize.h
rate_limit.o: /usr/include/bits/in.h /usr/include/endian.h
rate_limit.o: /usr/include/bits/endian.h /usr/include/bits/byteswap.h
rate_limit.o: /usr/include/arpa/inet.h ../include/application/rate_limit.h
rate_limit.o: ../include/shared/hash.h ../include/application/rl_stats.h
rate_limit.o: ../include/shared/constants.h
rate_limit.o: ../include/application/flow_stats.h
rate_limit.o: ../include/application/classifier.h ../configure/dward.config
rate_limit.o: ../include/application/conn_stats.h ../include/kernel/dward.h
dward_ioctl.o: /usr/include/sys/ioctl.h /usr/include/features.h
dward_ioctl.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
dward_ioctl.o: /usr/include/bits/ioctls.h /usr/include/asm/ioctls.h
dward_ioctl.o: /usr/include/asm/ioctl.h /usr/include/bits/ioctl-types.h
dward_ioctl.o: /usr/include/sys/ttydefaults.h ../include/kernel/dward.h
get_packet_info.o: /usr/include/sys/ioctl.h /usr/include/features.h
get_packet_info.o: /usr/include/sys/cdefs.h /usr/include/gnu/stubs.h
get_packet_info.o: /usr/include/bits/ioctls.h /usr/include/asm/ioctls.h
get_packet_info.o: /usr/include/asm/ioctl.h /usr/include/bits/ioctl-types.h
get_packet_info.o: /usr/include/sys/ttydefaults.h /usr/include/pthread.h
get_packet_info.o: /usr/include/sched.h /usr/include/bits/types.h
get_packet_info.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stddef.h
get_packet_info.o: /usr/include/time.h /usr/include/bits/sched.h
get_packet_info.o: /usr/include/signal.h /usr/include/bits/sigset.h
get_packet_info.o: /usr/include/bits/pthreadtypes.h
get_packet_info.o: /usr/include/bits/initspin.h /usr/include/bits/sigthread.h
get_packet_info.o: /usr/include/fcntl.h /usr/include/bits/fcntl.h
get_packet_info.o: /usr/include/sys/types.h /usr/include/stdio.h
get_packet_info.o: /usr/include/libio.h /usr/include/_G_config.h
get_packet_info.o: /usr/include/wchar.h /usr/include/bits/wchar.h
get_packet_info.o: /usr/include/gconv.h
get_packet_info.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stdarg.h
get_packet_info.o: /usr/include/bits/stdio_lim.h /usr/include/netinet/in.h
get_packet_info.o: /usr/include/stdint.h /usr/include/bits/wordsize.h
get_packet_info.o: /usr/include/bits/socket.h /usr/include/limits.h
get_packet_info.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/limits.h
get_packet_info.o: /usr/include/bits/sockaddr.h /usr/include/asm/socket.h
get_packet_info.o: /usr/include/asm/sockios.h /usr/include/bits/in.h
get_packet_info.o: /usr/include/endian.h /usr/include/bits/endian.h
get_packet_info.o: /usr/include/bits/byteswap.h /usr/include/linux/ip.h
get_packet_info.o: /usr/include/asm/byteorder.h /usr/include/asm/types.h
get_packet_info.o: /usr/include/linux/byteorder/little_endian.h
get_packet_info.o: /usr/include/linux/byteorder/swab.h
get_packet_info.o: /usr/include/linux/byteorder/generic.h
get_packet_info.o: /usr/include/linux/tcp.h /usr/include/linux/types.h
get_packet_info.o: /usr/include/linux/posix_types.h
get_packet_info.o: /usr/include/linux/stddef.h /usr/include/asm/posix_types.h
get_packet_info.o: /usr/include/linux/udp.h /usr/include/linux/icmp.h
get_packet_info.o: /usr/include/math.h /usr/include/bits/huge_val.h
get_packet_info.o: /usr/include/bits/mathdef.h /usr/include/bits/mathcalls.h
get_packet_info.o: /usr/include/sys/socket.h /usr/include/sys/uio.h
get_packet_info.o: /usr/include/bits/uio.h /usr/include/arpa/inet.h
get_packet_info.o: /usr/include/unistd.h /usr/include/bits/posix_opt.h
get_packet_info.o: /usr/include/bits/confname.h /usr/include/sys/time.h
get_packet_info.o: /usr/include/bits/time.h /usr/include/sys/select.h
get_packet_info.o: /usr/include/bits/select.h
get_packet_info.o: ../include/application/flow_stats.h
get_packet_info.o: ../include/shared/constants.h
get_packet_info.o: ../include/application/classifier.h
get_packet_info.o: ../include/shared/hash.h ../configure/dward.config
get_packet_info.o: ../include/application/conn_stats.h
get_packet_info.o: ../include/kernel/sniff.h
