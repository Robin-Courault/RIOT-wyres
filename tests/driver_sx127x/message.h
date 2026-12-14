#ifndef MESSAGE_H
#define MESSAGE_H

#include <stdbool.h>

#define MAX_MSG_LEN 128

typedef enum { RDV, SOS, LPP, IAM, PING, PONG, NONE } Action;

typedef struct {
  char src[MAX_MSG_LEN];
  char dest[MAX_MSG_LEN];
  bool is_channel;
  int message_number;
  Action action;
  char payload[MAX_MSG_LEN];
} Message;

// SETTERS
void setSrc(Message *msg, const char *src);
void setDest(Message *msg, const char *dest, bool is_channel);
void setMessageNumber(Message *msg, int number);
void setAction(Message *msg, Action actionType);
void setPayload(Message *msg, const char *payload);

// GETTERS
const char *getSrc(const Message *msg);
const char *getDest(const Message *msg);
bool isChannel(const Message *msg);
int getMessageNumber(const Message *msg);
const char *getAction(const Message *msg);
const char *getPayload(const Message *msg);

// SERIALIZATION / DESERIALIZATION
void serialized(const Message *msg, char *buffer);
void parseMessage(Message *msg, const char *raw);

#endif
