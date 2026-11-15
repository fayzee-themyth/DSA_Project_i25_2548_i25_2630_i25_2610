#ifndef STRUTIL_H
#define STRUTIL_H

const int TOKEN_LEN = 64;   // max characters in one token, including '\0'

// Splits a line into words separated by spaces or tabs.
int splitTokens(const char* line, char tokens[][TOKEN_LEN], int maxTokens);

// Turns text like "-42" into an int. Returns false if it isn't a number.
bool parseInt(const char* text, int& value);

// Returns true when two strings have the same characters.
bool sameText(const char* a, const char* b);

#endif