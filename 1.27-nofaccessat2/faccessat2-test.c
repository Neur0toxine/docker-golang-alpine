#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

int main(void) {
    if (faccessat(AT_FDCWD, "/", R_OK, AT_EACCESS) != 0)
        return 1;

    // The patched musl rejects flags that require faccessat2.
    return faccessat(AT_FDCWD, "/", R_OK, AT_SYMLINK_NOFOLLOW) != -1 || errno != EINVAL;
}
