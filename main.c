/*
task..

usage

task new <name>          create a new taskbook
task switch <taskbook>   switch to another taskbook
task add <what>          create a new task in a taskbook
task list                list tasks in a taskbook
task rem <task id>       remove a task from the taskbook
task complete <task id>  complete a task

later implimentation
task remind              prints "you have X tasks remainging" useful when opening a shell (bashrc)
*/

#include <stdio.h>
#include <sqlite3.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#include <stdlib.h>

void checkStore() {
    struct stat st;
    const char *home = getenv("HOME");
    if (home == NULL || home[0] == '\0') {
        fprintf(stderr, "HOME environment variable is not set\n");
        _exit(1);
    }
    const char *directories[] = {
        "/.local",
        "/.local/share",
        "/.local/share/taskbook"
    };
    char path[4096];
    for (size_t i = 0; i < sizeof(directories) / sizeof(directories[0]); i++) {
        if (snprintf(path, sizeof(path), "%s%s", home, directories[i]) >= (int)sizeof(path)) {
            fprintf(stderr, "taskbook path is too long\n");
            _exit(1);
        }
        if (stat(path, &st) == 0) {
            if (!S_ISDIR(st.st_mode)) {
                fprintf(stderr, "%s exists but is not a directory\n", path);
                _exit(1);
            }
        } else if (errno == ENOENT) {
            if (mkdir(path, 0755) != 0 && errno != EEXIST) {
                perror("mkdir");
                _exit(1);
            }
        } else {
            perror("mkdir");
            _exit(1);
        }
    }
}

int main(int argc, char **argv) {
    sqlite3 *db;
    char *binName = argv[0];
    checkStore();
    if (argc < 2) {
        fprintf(stderr, "usage: %s <command>\n", binName);
        return 1;
    }
    if (strcmp(argv[1], "new") == 0) {
        if (argc < 3) {
            fprintf(stderr, "usage: %s new <name>\n", binName);
            _exit(1);
        }
        const char *name = argv[2];
        if (name[0] == '\0' || strchr(name, '/') != NULL) {
            fprintf(stderr, "invalid taskbook name: %s\n", name);
            _exit(1);
        }
        const char *home = getenv("HOME");
        if (home == NULL || home[0] == '\0') {
            fprintf(stderr, "HOME environment variable is not set\n");
            _exit(1);
        }
        char dbname[4096];
        int written = snprintf(dbname, sizeof(dbname), "%s/.local/share/taskbook/%s.db", home, name);
        if (written < 0 || written >= (int)sizeof(dbname)) {
            fprintf(stderr, "taskbook database path is too long\n");
            _exit(1);
        }
        int rc = sqlite3_open(dbname, &db);
        if (rc != SQLITE_OK) {
            fprintf(stderr, "%s: Cannot open database: %s\n", binName, sqlite3_errmsg(db));
            sqlite3_close(db);
            _exit(1);
        }
        const char *sql =
            "CREATE TABLE IF NOT EXISTS tasks ("
            "id INTEGER PRIMARY KEY,"
            "what TEXT"
            ");"; // gets interprited as task.what (what is the task)
        char *err = NULL;
        rc = sqlite3_exec(db, sql, NULL, NULL, &err);
        if (rc != SQLITE_OK) {
            fprintf(stderr, "%s: SQL error: %s\n", binName, err);
            sqlite3_free(err);
        }
        sqlite3_close(db);
    }
    else if (strcmp(argv[1], "add"))
    return 0;
}