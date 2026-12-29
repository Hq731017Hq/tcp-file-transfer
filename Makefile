CC = gcc
CFLAGS = -Wall -g

all: server_download client_download server_upload client_upload

server_download: server_download.c
	$(CC) $(CFLAGS) -o server_download server_download.c

client_download: client_download.c
	$(CC) $(CFLAGS) -o client_download client_download.c

server_upload: server_upload.c
	$(CC) $(CFLAGS) -o server_upload server_upload.c

client_upload: client_upload.c
	$(CC) $(CFLAGS) -o client_upload client_upload.c

clean:
	rm -f server_download client_download server_upload client_upload *.o recv_*.txt

client_upload: client_upload.c
	gcc client_upload.c -o client_upload
