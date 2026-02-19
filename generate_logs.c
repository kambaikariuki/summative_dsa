#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    FILE* f = fopen("machine_logs.txt", "w");
    if(!f) {
        printf("Cannot open file\n");
        return 1;
    }

    srand(time(NULL));

    int year=2026, month=2, day=19;
    int hour, min, sec;
    char* statuses[] = {"OK", "WARNING:TEMP_HIGH", "WARNING:VIBRATION_HIGH", "ERROR:MOTOR_OVERLOAD", "ERROR:SENSOR_FAIL"};
    
    for(int i=0;i<50000;i++){  // ~1MB
        hour = rand()%24;
        min = rand()%60;
        sec = rand()%60;

        float temp = 70 + (rand()%100)/10.0; // 70.0 - 79.9
        float vib = (rand()%50)/100.0;        // 0.00 - 0.49g
        int status_idx = rand()%5;

        fprintf(f,"[%04d-%02d-%02d %02d:%02d:%02d] SENSOR:TEMP VALUE:%.1fC\n",year,month,day,hour,min,sec,temp);
        fprintf(f,"[%04d-%02d-%02d %02d:%02d:%02d] SENSOR:VIBRATION VALUE:%.2fg\n",year,month,day,hour,min,sec,vib);
        fprintf(f,"[%04d-%02d-%02d %02d:%02d:%02d] STATUS:%s\n",year,month,day,hour,min,sec,statuses[status_idx]);
    }

    fclose(f);
    printf("machine_logs.txt (~1MB) generated successfully.\n");
    return 0;
}
