FROM ubuntu:24.04
RUN apt-get update \
    && apt-get install -y --no-install-recommends clang-18 libclang-rt-18-dev llvm-18 make \
    && ln -s clang-18 /usr/bin/clang
