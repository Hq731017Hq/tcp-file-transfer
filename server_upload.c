#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8888
#define BUF_SIZE 1024
#define SAVE_UPLOAD "recv_upload.txt"

int main(void){
    int server_fd, new_fd;
    struct sockaddr_in serv_addr;
    socklen_t len = sizeof(serv_addr);

    server_fd = socket(AF_INET,SOCK_STREAM,0);
    int opt=1;
    setsockopt(server_fd,SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt));
    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=INADDR_ANY;
    serv_addr.sin_port=htons(PORT);
    bind(server_fd,(struct sockaddr *)&serv_addr,sizeof(serv_addr));
    listen(server_fd,5);
    printf("上传服务器启动，等待客户端上传\n");

    new_fd = accept(server_fd,(struct sockaddr *)&serv_addr,&len);

    off_t expect_size;
    read(new_fd,&expect_size,sizeof(off_t));
    printf("期待接收上传文件大小：%ld\n",expect_size);

    int fd = open(SAVE_UPLOAD,O_WRONLY|O_CREAT|O_TRUNC,0644);
    char buf[BUF_SIZE];
    ssize_t n;
    off_t total=0;
    while(total < expect_size && (n=read(new_fd,buf,BUF_SIZE))>0 ){
        write(fd,buf,n);
        total +=n;
    }
    close(fd);
    close(new_fd);
    close(server_fd);

    printf("服务器收到总字节：%ld\n",total);
    if(total == expect_size){
        printf("✅任务2文件上传完整成功！\n");
    }else{
        printf("❌上传不完整\n");
    }
    return 0;
}
