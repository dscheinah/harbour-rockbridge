#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc < 1 || setuid(0) < 0) {
        return 1;
    }
    return execv("/usr/sbin/appsupport-attach", argv);
}
