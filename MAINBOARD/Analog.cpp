/*
 * Analog.cpp
 *
 *  Created on: Oct 18, 2023
 *      Author: cristian
 */


#include "Analog.h"

float RP1  = 10000;
float RP2  = 20000;
float RSHUNT  = 150;


int read_ADvalue_row_ch0(char * device_name, int *value){
    int count,ret,fd,tmp;
    char buf[20];
    char filename[80];
    sprintf(filename,"/sys/bus/iio/devices/iio:device0/%s_raw",device_name);

    memset(buf,0,sizeof(buf));

    fd =open(filename,O_RDONLY);
    count = read(fd, buf, sizeof(buf));
    close(fd);
    if(count > 0 ){
        sscanf( buf, "%d", value );
        tmp = tmp & 0x0FFF;
        return 1;
    }else{
        printf("get AD error\n");
        return -1;
    }

}

int read_ADvalue_scale_ch0(float *value){
    int count,ret,fd,tmp;
    char buf[20];
    char filename[80];
    sprintf(filename,"/sys/bus/iio/devices/iio:device0/in_voltage_scale");

    memset(buf,0,sizeof(buf));

    fd =open(filename,O_RDONLY);
    count = read(fd, buf, sizeof(buf));
    close(fd);
    if(count > 0 ){
        sscanf( buf, "%f", value );
        tmp = tmp & 0x0FFF;
        return 1;
    }else{
        printf("get AD error\n");
        return -1;
    }

}





int read_ADvalue_row_ch1(char * device_name, int *value){
    int count,ret,fd,tmp;
    char buf[20];
    char filename[80];
    sprintf(filename,"/sys/bus/iio/devices/iio:device1/%s_raw",device_name);

    memset(buf,0,sizeof(buf));

    fd =open(filename,O_RDONLY);
    count = read(fd, buf, sizeof(buf));
    close(fd);
    if(count > 0 ){
        sscanf( buf, "%d", value );
        tmp = tmp & 0x0FFF;
        return 1;
    }else{
        printf("get AD error\n");
        return -1;
    }

}

int read_ADvalue_scale_ch1(float *value){
    int count,ret,fd,tmp;
    char buf[20];
    char filename[80];
    sprintf(filename,"/sys/bus/iio/devices/iio:device1/in_voltage_scale");

    memset(buf,0,sizeof(buf));

    fd =open(filename,O_RDONLY);
    count = read(fd, buf, sizeof(buf));
    close(fd);
    if(count > 0 ){
        sscanf( buf, "%f", value );
        tmp = tmp & 0x0FFF;
        return 1;
    }else{
        printf("get AD error\n");
        return -1;
    }

}




float read_ADvalue_ch0(char * device_name){
    float ret = 0.0;
    float temp_scale = 0;
    int temp_row = 0;
    read_ADvalue_scale_ch0(&temp_scale);
    read_ADvalue_row_ch0(device_name,&temp_row);
    ret = temp_row * temp_scale;
    return ret;

}


float read_ADvalue_ch1(char * device_name){
    float ret = 0.0;
    float temp_scale = 0;
    int temp_row = 0;
    read_ADvalue_scale_ch1(&temp_scale);
    read_ADvalue_row_ch1(device_name,&temp_row);
    ret = temp_row * temp_scale;
    return ret;
}
