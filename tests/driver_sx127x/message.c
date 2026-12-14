#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "message.h"

// UTILS
static const int action_number = 7;
static const char *action_strings[] = {"RDV",  "SOS",  "LPP", "IAM",
                                       "PING", "PONG", "NONE"};
/*
 * Parse une action en un enum
 *
 * @param str l'action sous format string
 * @return l'enum action correspondant. Si non trouver, return NONE
 */
Action parseAction(char *str) {
  for (int i = 0; i < action_number; i++)
    if (strcmp(str, action_strings[i]) == 0) {
      return i;
    }
  return action_number - 1;
}

// SETTERS

void setSrc(Message *msg,const char *src) {
  strncpy(msg->src, src, MAX_MSG_LEN - 1);
  msg->src[MAX_MSG_LEN - 1] = '\0';
}

void setDest(Message *msg, const char *dest, bool is_channel) {
  strncpy(msg->dest, dest, MAX_MSG_LEN - 1);
  msg->dest[MAX_MSG_LEN - 1] = '\0';
  msg->is_channel = is_channel;
}

void setMessageNumber(Message *msg, int number) {
  msg->message_number = number;
}

void setAction(Message *msg, Action actionType) { msg->action = actionType; }

void setPayload(Message *msg,const char *payload) {
  strncpy(msg->payload, payload, MAX_MSG_LEN - 1);
  msg->payload[MAX_MSG_LEN - 1] = '\0';
}

// GETTERS

const char *getSrc(const Message *msg) { return msg->src; }

const char *getDest(const Message *msg) { return msg->dest; }

int getMessageNumber(const Message *msg) { return msg->message_number; }

const char *getAction(const Message *msg) {
  if (msg->message_number < 0 || msg->message_number > 6) {
    return action_strings[6];
  }
  return action_strings[msg->message_number];
}

const char *getPayload(const Message *msg) { return msg->payload; }

// SERIALIZATION

void serialized(const Message *msg, char *buffer) {
  int written = 0;
  if (msg->action != NONE && msg->is_channel) {
    written =snprintf(buffer, MAX_MSG_LEN, "%s#%s:%d/%s:%s", msg->src, msg->dest,
             msg->message_number, action_strings[msg->action], msg->payload);
  }
  if (msg->action == NONE && msg->is_channel) {
    written =snprintf(buffer, MAX_MSG_LEN, "%s#%s:%d:%s", msg->src, msg->dest,
             msg->message_number, msg->payload);
  }
  if (msg->action != NONE && !msg->is_channel) {
    written =snprintf(buffer, MAX_MSG_LEN, "%s@%s:%d/%s:%s", msg->src, msg->dest,
             msg->message_number, action_strings[msg->action], msg->payload);
  }
  if (msg->action == NONE && !msg->is_channel) {
    written =snprintf(buffer, MAX_MSG_LEN, "%s@%s:%d:%s", msg->src, msg->dest,
             msg->message_number, msg->payload);
  }

  if(written <= 0 || written >= MAX_MSG_LEN){
      printf("Too long,truncated");
  }
}

enum parse_state {
  STATE_SRC,
  STATE_DEST,
  STATE_CHANNEL,
  STATE_NUM,
  STATE_ACTION,
  STATE_PAYLOAD
};

/*
 * @brief Fill a message struct with the data in raw
 * @param msg The data struct to fill
 * @param raw Serialized format
 */
void parseMessage(Message *msg,const char *raw) {
  char c;
  enum parse_state inner_state = STATE_SRC;
  char string_message_number[MAX_MSG_LEN] = {0};
  char string_message_action[MAX_MSG_LEN] = {0};

  const char *rptr = raw;
  char *wptr = msg->src;

  while ((c = *rptr++)) {
    switch (c) {
    case '@':
      if (inner_state == STATE_SRC) {
        *wptr = '\0';
        wptr = msg->dest;
        msg->is_channel = false;
        inner_state = STATE_DEST;
      }
      break;
    case '#':
      if (inner_state == STATE_SRC) {
        *wptr = '\0';
        wptr = msg->dest;
        msg->is_channel = true;
        inner_state = STATE_CHANNEL;
      }
      break;
    case ':':
      if (inner_state == STATE_DEST || inner_state == STATE_CHANNEL) {
        *wptr = '\0';
        wptr = string_message_number;
        inner_state = STATE_NUM;
      } else if (inner_state == STATE_NUM || inner_state == STATE_ACTION) {
        *wptr = '\0';
        wptr = msg->payload;
        inner_state = STATE_PAYLOAD;
      }
      break;
    case '/':
      if (inner_state == STATE_NUM) {
        *wptr = '\0';
        wptr = string_message_action;
        inner_state = STATE_ACTION;
      }
      break;
    default:
      *wptr++ = c;
      break;
    }
  }

  *wptr = '\0';

  msg->action = parseAction(string_message_action);
  msg->message_number = atoi(string_message_number);
}