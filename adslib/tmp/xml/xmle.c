/*
 * xmle.c - XML编码处理模块
 */

#include "xml.h"
#include <string.h>
#include <stdlib.h>

// XML实体编码
char* xml_encode_entity(const char *input)
{
    if (!input) return NULL;
    
    size_t len = strlen(input);
    size_t newlen = len;
    
    // 计算需要的额外空间
    for (size_t i = 0; i < len; i++) {
        switch (input[i]) {
            case '<': newlen += 3; break;  // &lt;
            case '>': newlen += 3; break;  // &gt;
            case '&': newlen += 4; break;  // &amp;
            case '"': newlen += 5; break;  // &quot;
            case '\'': newlen += 5; break; // &apos;
        }
    }
    
    char *output = malloc(newlen + 1);
    if (!output) return NULL;
    
    size_t j = 0;
    for (size_t i = 0; i < len; i++) {
        switch (input[i]) {
            case '<':
                strcpy(output + j, "&lt;");
                j += 4;
                break;
            case '>':
                strcpy(output + j, "&gt;");
                j += 4;
                break;
            case '&':
                strcpy(output + j, "&amp;");
                j += 5;
                break;
            case '"':
                strcpy(output + j, "&quot;");
                j += 6;
                break;
            case '\'':
                strcpy(output + j, "&apos;");
                j += 6;
                break;
            default:
                output[j++] = input[i];
                break;
        }
    }
    output[j] = '\0';
    
    return output;
}

// XML实体解码
char* xml_decode_entity(const char *input)
{
    if (!input) return NULL;
    
    size_t len = strlen(input);
    char *output = malloc(len + 1);
    if (!output) return NULL;
    
    size_t i = 0, j = 0;
    while (i < len) {
        if (input[i] == '&') {
            if (strncmp(input + i, "&lt;", 4) == 0) {
                output[j++] = '<';
                i += 4;
            } else if (strncmp(input + i, "&gt;", 4) == 0) {
                output[j++] = '>';
                i += 4;
            } else if (strncmp(input + i, "&amp;", 5) == 0) {
                output[j++] = '&';
                i += 5;
            } else if (strncmp(input + i, "&quot;", 6) == 0) {
                output[j++] = '"';
                i += 6;
            } else if (strncmp(input + i, "&apos;", 6) == 0) {
                output[j++] = '\'';
                i += 6;
            } else {
                output[j++] = input[i++];
            }
        } else {
            output[j++] = input[i++];
        }
    }
    output[j] = '\0';
    
    return output;
}

// UTF-8编码转换
int utf8_to_gb2312(const char *utf8, char *gb2312, int gb2312_len)
{
    // 简化实现：直接复制
    strncpy(gb2312, utf8, gb2312_len - 1);
    gb2312[gb2312_len - 1] = '\0';
    return strlen(gb2312);
}

int gb2312_to_utf8(const char *gb2312, char *utf8, int utf8_len)
{
    // 简化实现：直接复制
    strncpy(utf8, gb2312, utf8_len - 1);
    utf8[utf8_len - 1] = '\0';
    return strlen(utf8);
}
