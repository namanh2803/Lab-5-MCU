#ifndef INC_COMMAND_PARSER_H_
#define INC_COMMAND_PARSER_H_

#include <stdint.h>

#define MAX_BUFFER_SIZE 30

typedef enum {
	CMD_NONE = 0,
	CMD_RST,
	CMD_OK
} CommandType_t;

extern uint8_t temp;
extern uint8_t buffer[MAX_BUFFER_SIZE];
extern uint8_t index_buffer;
extern uint8_t buffer_flag;

extern uint8_t command_flag;
extern CommandType_t command_data;

void command_parser_fsm(void);

#endif /* INC_COMMAND_PARSER_H_ */
