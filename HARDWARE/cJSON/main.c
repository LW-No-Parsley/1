#include <stdio.h>
#include <stdlib.h>  // 添加这个头文件
#include "cJSON.h"

void main(){
    char *soil_temperature_str = "25.5";
    char *soil_humidity_str = "60.0";
    char *soil_BEEP_str = "1";
    double soil_temperature = atof(soil_temperature_str);
    double soil_humidity = atof(soil_humidity_str);
    double soil_BEEP = atof(soil_BEEP_str);
    
    cJSON *root = cJSON_CreateObject();   

    cJSON_AddNumberToObject(root, "soil_temperature", soil_temperature);
    cJSON_AddNumberToObject(root, "soil_humidity", soil_humidity);
    cJSON_AddNumberToObject(root, "soil_humidity", soil_BEEP);

    char *json_string = cJSON_Print(root);   

    printf(" %s\r\n", json_string);
    
    // 记得释放内存
    cJSON_Delete(root);
    free(json_string);
}