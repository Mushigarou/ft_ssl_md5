FROM debian:trixie-slim

# gcc + make: build | valgrind: memory checks | gdb: debugger
# openssl + coreutils (md5sum, sha256sum): reference hashes to compare with
# xxd + bsdextrautils (hexdump): look at raw bytes
RUN apt-get update \
 && apt-get install -y --no-install-recommends \
      gcc make libc6-dev valgrind gdb openssl coreutils xxd bsdextrautils \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /ft_md5
