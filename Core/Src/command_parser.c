#include "command_parser.h"
#include <string.h>

typedef enum {
	PARSER_WAIT_START = 0,
	PARSER_READ_CMD
} ParserState_t;

uint8_t temp = 0;
uint8_t buffer[MAX_BUFFER_SIZE];
uint8_t index_buffer = 0;
uint8_t buffer_flag = 0;

uint8_t command_flag = 0;
CommandType_t command_data = CMD_NONE;

static ParserState_t parser_state = PARSER_WAIT_START;
static char cmd_buf[MAX_BUFFER_SIZE];
static uint8_t cmd_idx = 0;
static uint8_t read_idx = 0;

static void parse_command_string(const char *str) {
	if (strcmp(str, "RST") == 0) {
		command_data = CMD_RST;
		command_flag = 1;
	} else if (strcmp(str, "OK") == 0) {
		command_data = CMD_OK;
		command_flag = 1;
	}
}

void command_parser_fsm(void) {
	while (read_idx != index_buffer) {
		uint8_t ch = buffer[read_idx++];
		if (read_idx >= MAX_BUFFER_SIZE) {
			read_idx = 0;
		}

		switch (parser_state) {
		case PARSER_WAIT_START:
			if (ch == '!' || ch == '?') {
							cmd_idx = 0;
							parser_state = PARSER_READ_CMD;
						} else if (ch == 'R') {
							cmd_idx = 0;
							cmd_buf[cmd_idx++] = 'R';
							parser_state = PARSER_READ_CMD;
						}
						break;

		case PARSER_READ_CMD:
			if (ch == '#') {
				cmd_buf[cmd_idx] = '\0';
				parse_command_string(cmd_buf);
				cmd_idx = 0;
				parser_state = PARSER_WAIT_START;
			} else if (ch == '!') {
				cmd_idx = 0;
			} else if (cmd_idx < (MAX_BUFFER_SIZE - 1)) {
				cmd_buf[cmd_idx++] = (char)ch;
			} else {
				cmd_idx = 0;
				parser_state = PARSER_WAIT_START;
			}
			break;

		default:
			parser_state = PARSER_WAIT_START;
			break;
		}
	}
}
