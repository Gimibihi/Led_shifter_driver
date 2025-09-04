#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>

#define SPI_DEVICE "/dev/spidev0.0"

int main() {
    int fd;
    uint8_t data;
    int ret;

    // Open SPI device
    fd = open(SPI_DEVICE, O_RDWR);
    if(fd < 0) {
        perror("Failed to open SPI device");
        return 1;
    }

    // SPI settings
    uint8_t mode = 0;          
    uint8_t bits = 8;          
    uint32_t speed = 1000000;  

    ioctl(fd, SPI_IOC_WR_MODE, &mode);
    ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &bits);
    ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed);

    while(1){
        for(int i = 0;i<100;i++){
        data = i; 
        ret = write(fd, &data, 1);
        if(ret != 1) perror("SPI write failed");
        usleep(100000);
        }
        // data = 10;
        // ret = write(fd, &data, 1);
        // if(ret != 1) perror("SPI write failed");
        // usleep(100000);
    }
    close(fd);
    return 0;
}
