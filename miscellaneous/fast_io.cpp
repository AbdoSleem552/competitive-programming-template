const int SZ = 1 << 16;
char buf[SZ];
int pos, len;
 
char next_char(){
    if (pos == len) {
        pos = 0;
        len = (int)fread(buf, 1, SZ, stdin);
        if (!len) return EOF;
    }
    return buf[pos++];
}
 
ll read_int() {
    ll x, sgn = 1;
    char ch;
    while (!isdigit(ch=next_char())) {
        if (ch == '-') sgn *= -1;
    }
    x = ch - '0';
    while (isdigit(ch = next_char())) x = x * 10 + (ch - '0');
    return x * sgn;
}
