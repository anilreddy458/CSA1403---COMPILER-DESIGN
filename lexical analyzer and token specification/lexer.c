#include <stdio.h>
#include <string.h>
#include <ctype.h>

int count = 0;

void show(const char *type, const char *tok) {
    printf("%-12s : %s\n", type, tok);
    count++;
}

int isKeyword(const char *s) {
    const char *kw[] = {"int","float","char","double","void","if","else",
                        "for","while","do","return","break","continue"};
    int i, n = sizeof(kw) / sizeof(kw[0]);
    for (i = 0; i < n; i++)
        if (strcmp(s, kw[i]) == 0) return 1;
    return 0;
}

int main(void) {
    FILE *fp = fopen("input.txt", "r");
    int c, d, i;
    char buf[100];

    if (fp == NULL) {
        printf("Cannot open input.txt\n");
        return 1;
    }

    while ((c = fgetc(fp)) != EOF) {
        if (isspace(c))                      /* ignore spaces */
            continue;

        if (c == '/') {                      /* check for comments */
            d = fgetc(fp);
            if (d == '/') {
                while ((c = fgetc(fp)) != EOF && c != '\n');
                continue;
            }
            if (d == '*') {
                int prev = 0;
                while ((c = fgetc(fp)) != EOF) {
                    if (prev == '*' && c == '/') break;
                    prev = c;
                }
                continue;
            }
            ungetc(d, fp);
            c = '/';
        }

        i = 0;
        if (isalpha(c) || c == '_') {        /* keyword or identifier */
            while (c != EOF && (isalnum(c) || c == '_')) {
                if (i < 99) buf[i++] = c;
                c = fgetc(fp);
            }
            buf[i] = '\0';
            ungetc(c, fp);
            show(isKeyword(buf) ? "Keyword" : "Identifier", buf);
        }
        else if (isdigit(c)) {               /* number */
            while (c != EOF && (isdigit(c) || c == '.')) {
                if (i < 99) buf[i++] = c;
                c = fgetc(fp);
            }
            buf[i] = '\0';
            ungetc(c, fp);
            show("Number", buf);
        }
        else if (c == '"') {                 /* string */
            buf[i++] = c;
            while ((c = fgetc(fp)) != EOF) {
                if (i < 97) buf[i++] = c;
                if (c == '"') break;
                if (c == '\\' && (c = fgetc(fp)) != EOF && i < 97) buf[i++] = c;
            }
            buf[i] = '\0';
            show("String", buf);
        }
        else if (strchr("+-*/%=<>!&|", c)) { /* operator */
            buf[0] = c;
            buf[1] = '\0';
            d = fgetc(fp);
            if (d != EOF && ((d == '=' && c != '&' && c != '|')
                || (d == c && strchr("+-&|<>", c)))) {
                buf[1] = d;
                buf[2] = '\0';
            } else {
                ungetc(d, fp);
            }
            show("Operator", buf);
        }
        else {
            buf[0] = c;
            buf[1] = '\0';
            show(strchr("(){}[];,", c) ? "Delimiter" : "Unknown", buf);
        }
    }

    fclose(fp);
    printf("\nTotal number of tokens = %d\n", count);
    return 0;
}
