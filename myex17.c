#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
/*
#define MAX_DATA 512
#define MAX_ROWS 100*/

#define DIE(msg) die(msg, conn)


struct Address {
    int id;
    int set;
    char *name;
    char *email;
};

struct Database {
    int max_data;
    int max_rows;
    struct Address *rows;
};


struct Connection {
    FILE *file;
    struct Database *db;
};

void Database_close(struct Connection *conn);


void die(const char *message, struct Connection *conn)
{   
    if(conn)
    {
        Database_close(conn);
    }

    if(errno) {
        perror(message);
    } else {
        printf("ERROR: %s\n", message);
    }

    exit(1);
}

void Address_print(struct Address *addr)
{
    printf("%d %s %s\n",
            addr->id, addr->name, addr->email);
}

void Database_load(struct Connection *conn)
{
    fread(&conn->db->max_data, sizeof(int), 1, conn->file);
    fread(&conn->db->max_rows, sizeof(int), 1, conn->file);

    conn->db->rows = malloc(sizeof(struct Address) * conn->db->max_rows);
    if(!conn->db->rows) DIE("Memory error");

    for(int i = 0; i < conn->db->max_rows; i++) {
        struct Address *addr = &conn->db->rows[i];
        addr->name = malloc(conn->db->max_data);
        addr->email = malloc(conn->db->max_data);
        if(!addr->name || !addr->email) DIE("Memory error");

        fread(&addr->id, sizeof(int), 1, conn->file);
        fread(&addr->set, sizeof(int), 1, conn->file);
        fread(addr->name, conn->db->max_data, 1, conn->file);
        fread(addr->email, conn->db->max_data, 1, conn->file);
    }
}


struct Connection *Database_open(const char *filename, char mode)
{
    struct Connection *conn = malloc(sizeof(struct Connection));
    if(!conn) DIE("Memory error");

    conn->db = malloc(sizeof(struct Database));
    if(!conn->db) DIE("Memory error");

    if(mode == 'c') {
        conn->file = fopen(filename, "w"); //fopen "w" is to create file
    } else {
        conn->file = fopen(filename, "r+");

        if(conn->file) {
            Database_load(conn);
        }
    }

    if(!conn->file) DIE("Failed to open the file");

    return conn;
}

void Database_close(struct Connection *conn)
{
    if(conn) {
        if(conn->file) fclose(conn->file);
        if(conn->db) free(conn->db);
        free(conn);
    }
}

void Database_write(struct Connection *conn)
{
    rewind(conn->file);

    fwrite(&conn->db->max_data, sizeof(int), 1, conn->file);
    fwrite(&conn->db->max_rows, sizeof(int), 1, conn->file);

    for(int i = 0; i < conn->db->max_rows; i++) {
        struct Address *addr = &conn->db->rows[i];
        fwrite(&addr->id, sizeof(int), 1, conn->file);
        fwrite(&addr->set, sizeof(int), 1, conn->file);
        fwrite(addr->name, conn->db->max_data, 1, conn->file);
        fwrite(addr->email, conn->db->max_data, 1, conn->file);
    }

    fflush(conn->file);
}


void Database_create(struct Connection *conn, int max_data, int max_rows)
{
    conn->db->max_data = max_data;
    conn->db->max_rows = max_rows;

    conn->db->rows = malloc(sizeof(struct Address) * max_rows);
    if(!conn->db->rows) DIE("Memory error");

    for(int i = 0; i < max_rows; i++) {
        struct Address *addr = &conn->db->rows[i];
        addr->id = i;
        addr->set = 0;
        addr->name = malloc(max_data);
        addr->email = malloc(max_data);
        if(!addr->name || !addr->email) DIE("Memory error");
    }
}


void Database_set(struct Connection *conn, int id, const char *name, const char *email) //* kan cheng shu zu
{
    struct Address *addr = &conn->db->rows[id];
    if(addr->set) DIE("Already set, delete it first");

    addr->set = 1;
    // WARNING: bug, read the "How To Break It" and fix this
    char *res = strncpy(addr->name, name, conn->db->max_data-1);
    addr->name[conn->db->max_data-1] = '\0';
    // demonstrate the strncpy bug
    if(!res) DIE("Name copy failed");

    res = strncpy(addr->email, email, conn->db->max_data-1);
    addr->email[conn->db->max_data-1] = '\0';    //solution? 
    if(!res) DIE("Email copy failed");
}

void Database_get(struct Connection *conn, int id)
{
    struct Address *addr = &conn->db->rows[id];

    if(addr->set) {
        Address_print(addr);
    } else {
        DIE("ID is not set");
    }
}

void Database_delete(struct Connection *conn, int id)
{
    struct Address addr = {.id = id, .set = 0};
    conn->db->rows[id] = addr;
}

void Database_list(struct Connection *conn)
{
    int i = 0;
    struct Database *db = conn->db;

    for(i = 0; i < conn->db->max_rows-1; i++) {
        struct Address *cur = &db->rows[i];

        if(cur->set) {
            Address_print(cur);
        }
    }
}

int main(int argc, char *argv[])
{
    int max_data = 0;
    int max_rows = 0;

    printf("请输入 max_data 和 max_rows：");
    if(scanf("%d %d", &max_data, &max_rows) != 2) {
        fprintf(stderr, "输入格式错误，应为两个整数。\n");
        return 1;
    }

    if(argc < 3) die("USAGE: ex17 <dbfile> <action> [action params]", NULL);

    char *filename = argv[1];
    char action = argv[2][0];
    struct Connection *conn = Database_open(filename, action);

    int id = 0;
    if(argc > 3) id = atoi(argv[3]);
    if(action != 'c' && id >= conn->db->max_rows) DIE("ID 超出范围");

    switch(action) {
        case 'c':
            Database_create(conn, max_data, max_rows);
            Database_write(conn);
            break;
        case 'g':
            if(argc != 4) DIE("Need an id to get");
            Database_get(conn, id);
            break;
        case 's':
            if(argc != 6) DIE("Need id, name, email to set");
            Database_set(conn, id, argv[4], argv[5]);
            Database_write(conn);
            break;
        case 'd':
            if(argc != 4) DIE("Need id to delete");
            Database_delete(conn, id);
            Database_write(conn);
            break;
        case 'l':
            Database_list(conn);
            break;
        default:
            DIE("Invalid action");
    }

    Database_close(conn);
    return 0;
}
