#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/stat.h>

#define PORT 8888
#define BUF_SIZE 1024
#define FILE_NAME "test_send.txt"

int main(void){
    int server_fd, new_fd;
    struct sockaddr_in serv_addr;
    socklen_t len = sizeof(serv_addr);

    //1 创建socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_fd <0){ perror("socket");exit(1); }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    int opt =1;
    setsockopt(server_fd,SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt));

    bind(server_fd,(struct sockaddr *)&serv_addr, sizeof(serv_addr));
    listen(server_fd,5);
    printf("服务器启动，端口%d，等待客户端连接...\n",PORT);

    new_fd = accept(server_fd,(struct sockaddr *)&serv_addr,&len);
    printf("客户端已连接\n");

    //获取文件大小
    struct stat st;
    stat(FILE_NAME,&st);
    off_t file_size = st.st_size;
    printf("待发送文件大小：%ld 字节\n",file_size);

    //第一步：发送文件大小给客户端
    write(new_fd,&file_size, sizeof(off_t));

    //打开待发送文件
    int fd = open(FILE_NAME,O_RDONLY);
    char buf[BUF_SIZE];
    ssize_t n;
    //循环读文件，发送socket
    while( (n=read(fd,buf,BUF_SIZE)) >0 ){
        write(new_fd,buf,n);
    }
    close(fd);
    close(new_fd);
    close(server_fd);
    printf("文件发送完成\n");
    return 0;
}
