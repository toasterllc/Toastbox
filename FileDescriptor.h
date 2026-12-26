#pragma once
#include <cassert>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <unistd.h>
#include "RuntimeError.h"
#include "Uniqued.h"

namespace Toastbox {

struct FileDescriptor : Uniqued<int, ::close> {
    FileDescriptor() = default;
    FileDescriptor(int fd) : Uniqued(_Validate(fd)) {}
    
    static int _Validate(int fd) {
        if (fd < 0) throw RuntimeError("invalid file descriptor (%d): %s", fd, strerror(errno));
        return fd;
    }
};

}
