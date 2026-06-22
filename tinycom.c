#include <sys/poll.h>
#include <unistd.h>
#include <poll.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <stdio.h>
#include <unistd.h>


int main(int argc, char *argv[]) {
	struct termios oldt, newt;

	tcgetattr(STDIN_FILENO, &oldt);

	newt = oldt;
	newt.c_lflag &= ~(ICANON | ECHO);

	tcsetattr(STDIN_FILENO, TCSANOW, &newt);

	printf("%s", argv[1]);
	int argv_fd = open(argv[1], O_RDWR | O_NOCTTY);
	if (argv_fd == -1) 
	{
		perror("File opening failure. ");
		return -1;
	}

	struct pollfd fds[2];

	fds[0].fd = STDIN_FILENO;
	fds[0].events = POLLIN;


	fds[1].fd = argv_fd;
	fds[1].events = POLLIN;


	while(1) {
		int pollstatus = poll(fds,2,-1);
		if (pollstatus == -1) {
			perror("Poll failed. ");
		}

		// if input
		if (fds[0].revents & POLLIN ) {
			char buf[256];
			int n = read(STDIN_FILENO,buf,sizeof(buf));
			if (n == -1) {
				perror("Read failure. ");
				return -1;
			}
			int write_status = write(fds[1].fd,buf,n);
			if (write_status  == -1) {
				perror("Writing failure. ");
				return -1;
			}
		}

		if (fds[1].revents &  POLLIN) {
			char buf[256];
			int n = read(argv_fd,buf,sizeof(buf));
			if (n == -1) {
				perror("Read failure. ");
				return -1;
			}
			int write_status = write(STDOUT_FILENO,buf,n);
			if (write_status  == -1) {
				perror("Writing failure. ");
				return -1;
			}
		}
	}
}
