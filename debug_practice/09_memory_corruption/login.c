#include <stdio.h>
#include <string.h>

struct session
{
    char user[8];
    int is_admin;
    int login_count;
};

static struct session current;

static void start_session(const char *user)
{
    current.is_admin = strcmp(user, "root") == 0;
    current.login_count = 1;
    strcpy(current.user, user);
}

int main(int argc, char *argv[])
{
    const char *user = argc > 1 ? argv[1] : "guest";
    start_session(user);

    printf("user: %s\n", current.user);
    if (current.is_admin)
        printf("ACCESS: admin panel unlocked\n");
    else
        printf("ACCESS: normal user\n");
    return 0;
}
