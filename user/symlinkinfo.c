#include "kernel/types.h"
#include "kernel/stat.h"
#include "user.h"
#include "kernel/fs.h"

char*
fmtname(char *path)
{
    static char buf[DIRSIZ+1];
    char *p;

    // Find first character after last slash.
    for(p=path+strlen(path); p >= path && *p != '/'; p--)
        ;
    p++;

    // Return blank-padded name.
    if(strlen(p) >= DIRSIZ)
        return p;
    memmove(buf, p, strlen(p));
    memset(buf+strlen(p), ' ', DIRSIZ-strlen(p));
    return buf;
}

void
symlinkinfo(char *path)
{
    char buf[512], *p;
    int fd;
    struct dirent de;
    struct stat st;

    if((fd = open(path, 0)) < 0){
        fprintf(2, "symlinkinfo: cannot open %s\n", path);
        return;
    }

    if(fstat(fd, &st) < 0){
        fprintf(2, "Symlinkinfo: cannot stat %s\n", path);
        close(fd);
        return;
    }

    switch(st.type){
        case T_FILE:
        break;

        case T_DIR:
        if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
            printf("Symlinkinfo: path too long\n");
            break;
        }
        strcpy(buf, path);
        p = buf+strlen(buf);
        *p++ = '/';
        while(read(fd, &de, sizeof(de)) == sizeof(de)){
            if(de.inum == 0)
                continue;
            memmove(p, de.name, DIRSIZ);
            p[DIRSIZ] = 0;
            if(stat(buf, &st) < 0){
                printf("Symlinkinfo: cannot stat %s\n", buf);
                continue;
            }
            int sizeInBytes = st.size / 512;
            if(st.size % 512 != 0)
                sizeInBytes++;
            if(st.type == 4){
                int tmpfd;
                char tmpbuf[128];
                int link_size;
                tmpfd = open(buf, 0x008);
                read(tmpfd, tmpbuf, sizeof(tmpbuf));
                printf("%s -> %s", fmtname(buf), tmpbuf);
            }
        }
        break;
    }
    close(fd);
}

int
main(int argc, char *argv[])
{
    int i;
    if(argc < 2){
        symlinkinfo(".");
        exit();
    }
    for(i=1; i<argc; i++)
        symlinkinfo(argv[i]);
    exit();
}