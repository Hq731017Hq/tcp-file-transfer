#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8888
#define BUF_SIZE 1024
#define RECV_FILE "recv_download.txt"

int main(void){
    int sockfd;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET,SOCK_STREAM,0);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    //本机测试写127.0.0.1
    inet_pton(AF_INET,"127.0.0.1",&serv_addr.sin_addr);

    connect(sockfd,(struct sockaddr *)&serv_addr,sizeof(serv_addr));

    off_t expect_size;
    //先读取服务器发来的文件大小
    read(sockfd,&expect_size, sizeof(off_t));
    printf("预期接收文件大小：%ld 字节\n",expect_size);

    int fd = open(RECV_FILE,O_WRONLY|O_CREAT|O_TRUNC,0644);
    char buf[BUF_SIZE];
    ssize_t n;
    off_t total_recv = 0;

    //循环接收数据写入本地文件
    while( total_recv < expect_size && (n=read(sockfd,buf,BUF_SIZE))>0 ){
        write(fd,buf,n);
        total_recv += n;
    }
    close(fd);
    close(sockfd);

    printf("实际接收字节：%ld\n", total_recv);
    if(total_recv == expect_size){
        printf("✅任务1文件下载传输完整成功！\n");
    }else{
        printf("❌传输不完整！\n");
    }
    return 0;
}
