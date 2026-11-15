#include "strutil.h"

static bool isSpace(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

int splitTokens(const char* line, char tokens[][TOKEN_LEN], int maxTokens)
{
    int count = 0;
    int i = 0;

    while (line[i] != '\0' && count < maxTokens)
    {
        while (isSpace(line[i]))
            i++;
        if (line[i] == '\0')
            break;

        int len = 0;
        while (line[i] != '\0' && !isSpace(line[i]))
        {
            if (len < TOKEN_LEN - 1)
            {
                tokens[count][len] = line[i];
                len++;
            }
            i++;
        }
        tokens[count][len] = '\0';
        count++;
    }
    return count;
}

bool parseInt(const char* text, int& value)
{
    int i = 0;
    int sign = 1;

    if (text[0] == '-')
    {
        sign = -1;
        i = 1;
    }
    else if (text[0] == '+')
    {
        i = 1;
    }

    if (text[i] == '\0')
        return false;

    int result = 0;
    for (; text[i] != '\0'; i++)
    {
        if (text[i] < '0' || text[i] > '9')
            return false;
        result = result * 10 + (text[i] - '0');
    }

    value = sign * result;
    return true;
}

bool sameText(const char* a, const char* b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if (a[i] != b[i])
            return false;
        i++;
    }
    return a[i] == b[i];
}