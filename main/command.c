#include "command.h"


void command_handler(uint8_t * data, uint16_t len)
{
    uint8_t cmd_id = data[0];
    switch(cmd_id)
    {
        //Changes the string on screen
        case 0x01:
        char str_buff[len-1];
        for(int i = 0; i < len; i++)
        {
            if (i+1 == len)
            {
                str_buff[i] = 0x0A;
            }
            else
            {
                str_buff[i] = data[i+1];
            }
        }
        ani_str_set(&main_seq.proc[0], str_buff);
    }
}
