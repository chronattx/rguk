#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OK 0
#define DIDNTOPEN 1
#define BADUSERINPUT 2

int gcd(int a, int b) {
    a = abs(a);
    b = abs(b);
    while (a != 0 && b != 0) {
        if (a > b) a %= b;
        else       b %= a;
    }
    return a + b;
}

int lcd(int a, int b) {
    a = abs(a);
    b = abs(b);
    return a * b / gcd(a, b);
}

typedef struct {
    int integer;      
    int numerator;
    int denominator;
} MixedFraction;

MixedFraction mfinit(int i, int n, int d) {
    MixedFraction mf;
    mf.integer     = i;
    mf.numerator   = n;
    mf.denominator = d;
    return mf;
}

MixedFraction correct(MixedFraction mf) {
    if (mf.numerator < 0) {
        int n = -mf.numerator / mf.denominator + 1;
        mf.numerator = mf.denominator * n - mf.numerator;
        mf.integer -= n;
    }
    if (mf.numerator >= mf.denominator) {
        if (mf.integer < 0) mf.integer -= mf.numerator / mf.denominator;
        else                mf.integer += mf.numerator / mf.denominator;

        mf.numerator %= mf.denominator;
    }
    int g = gcd(mf.numerator, mf.denominator);
    if (g != 1) {
        mf.numerator /= g;
        mf.denominator /= g;
    }
    return mf;
}

MixedFraction mfenter() {
    int i, n, d;
    while (1) {
        printf("enter fraction's integer: ");
        if (scanf("%d", &i) == 1) break;
        printf("try again\n");
    }
    while (1) {
        printf("enter fraction's numerator: ");
        if (scanf("%d", &n) == 1) break;
        printf("try again\n");
    }
    while (1) {
        printf("enter fraction's denominator: ");
        if (scanf("%d", &d) == 1) break;
        printf("try again\n");
    }
    return correct(mfinit(i, n, d));
}

void mfprint(MixedFraction mf) {
    if (mf.numerator == 0) printf("%d\n", mf.integer);
    else {
        int dashlen = 0, spacelen = 1;
        for (int a = abs(mf.denominator); a > 0; a /= 10) dashlen++;
        for (int a = abs(mf.integer)    ; a > 0; a /= 10) spacelen++;
        if (mf.integer < 0) spacelen++;
        
        for (int i = 0; i < spacelen; i++) printf(" ");
        printf("%d\n", mf.numerator);

        printf("%d ", mf.integer);
        for (int i = 0; i < dashlen; i++) printf("-");
        printf("\n");

        for (int i = 0; i < spacelen; i++) printf(" ");
        printf("%d\n", mf.denominator);
    }
}

MixedFraction mfsum(MixedFraction a, MixedFraction b) {
    MixedFraction c;
    c.integer     = a.integer + b.integer;
    c.denominator = lcd(a.denominator, b.denominator);
    c.numerator   = c.denominator / a.denominator * a.numerator + c.denominator / b.denominator * b.numerator;
    return correct(c);
}

MixedFraction mfdif(MixedFraction a, MixedFraction b) {
    MixedFraction c;
    c.integer     = a.integer - b.integer;
    c.denominator = lcd(a.denominator, b.denominator);
    c.numerator   = c.denominator / a.denominator * a.numerator - c.denominator / b.denominator * b.numerator;
    return correct(c);
}

MixedFraction mfmul(MixedFraction a, MixedFraction b) {
    MixedFraction c;
    c.integer     = a.integer * b.integer;
    c.denominator = a.denominator * b.denominator;
    c.numerator   = a.numerator * b.numerator + a.integer * a.denominator * b.numerator + b.integer * b.denominator * a.numerator;
    return correct(c);
}

MixedFraction mfdiv(MixedFraction a, MixedFraction b) {
    MixedFraction c;
    c.integer     = 0;
    c.denominator = a.denominator * (b.numerator + b.integer * b.denominator);
    c.numerator   = b.denominator * (a.numerator + a.integer * a.denominator);
    return correct(c);
}

MixedFraction mfintofdiv(MixedFraction a, MixedFraction b) {
    a = mfdiv(a, b);
    a.numerator = 0;
    return a;
}

MixedFraction mfremofdiv(MixedFraction a, MixedFraction b) {
    a = mfdiv(a, b);
    a.integer = 0;
    return a;
}

int calculator_cycle() {
    MixedFraction a = mfenter(), b;
    int choice = -1;
    while (choice != 0) {
        printf("your fraction:\n");
        mfprint(a);
        printf("actions:\n");
        printf("1. add\n");
        printf("2. substract\n");
        printf("3. multiply\n");
        printf("4. divide\n");
        printf("5. int of division\n");
        printf("6. rem of division\n");
        printf("0. close\n");

        while (1) {
            if (scanf("%d", &choice) == 1 || choice < 0 || choice > 6) break;
            printf("try again\n");
        }
        switch (choice)
        {
        case 0:
            return OK;
        case 1:
            b = mfenter();
            a = mfsum(a, b);
            break;
        case 2:
            b = mfenter();
            a = mfdif(a, b);
            break;
        case 3:
            b = mfenter();
            a = mfmul(a, b);
            break;
        case 4:
            b = mfenter();
            a = mfdiv(a, b);
            break;
        case 5:
            b = mfenter();
            a = mfintofdiv(a, b);
            break;
        case 6:
            b = mfenter();
            a = mfremofdiv(a, b);
            break;
        default:
            break;
        }
    }
    return OK;
}

unsigned char reversebyte(unsigned char b) {
    unsigned char rev = 0;
    for (int i = 0; i < 8; i++) {
        rev |= (b & 1) << (7 - i);
        b >>= 1;
    }
    return rev;
}

void encrypt_block(unsigned char block[4]) {
    block[3] = reversebyte(block[3]);
    block[2] ^= block[1];
    block[1] = (block[1] << 6) | (block[1] >> 2);
    block[0] ^= block[3];
}

void decrypt_block(unsigned char block[4]) {
    block[0] ^= block[3];
    block[1] = (block[1] << 2) | (block[1] >> 6);
    block[2] ^= block[1];
    block[3] = reversebyte(block[3]);
}

int encrypt(char * filename) {
    FILE * fp1 = fopen(filename, "r");
    if (fp1 == NULL) return DIDNTOPEN;

    FILE * fp2 = fopen("encrypt.txt", "w");
    if (fp2 == NULL) {fclose(fp1); return DIDNTOPEN;}

    size_t n = 4;
    unsigned char block[4];
    while (1) {
        n = fread(block, 1, 4, fp1);
        if (n == 0) break;
        if (n < 4) for (size_t i = n; i < 4; i++) block[i] = 0;

        encrypt_block(block);
        fwrite(block, 1, 4, fp2);
    }
    
    fclose(fp1);
    fclose(fp2);
    return OK;
}

int decrypt(char * filename) {
    FILE * fp1 = fopen(filename, "r");
    if (fp1 == NULL) return DIDNTOPEN;

    FILE * fp2 = fopen("decrypt.txt", "w");
    if (fp2 == NULL) {fclose(fp1); return DIDNTOPEN;}

    size_t n = 4;
    unsigned char block[4];
    while (1) {
        n = fread(block, 1, 4, fp1);
        if (n == 0) break;
        if (n < 4) for (size_t i = n; i < 4; i++) block[i] = 0;

        decrypt_block(block);
        fwrite(block, 1, 4, fp2);
    }
    
    fclose(fp1);
    fclose(fp2);
    return OK;
}

int get_day(int year, int month, int day) {
    int n = 0;
    if (month == 1 || month == 2) {
        n++;
        if (year % 100 != 0) {
            if (100 % 4 != 0) n++;
        }
        else if ((year / 1000) % 4 != 0 || (year / 100 % 10) % 4 != 0) n++;
    }
    return ((int) (365.25 * (year % 100)) + (int) (30.56 * month) + day + n) % 7;
}

int write_date(char * filename) {
    FILE * fp1 = fopen(filename, "r");
    if (fp1 == NULL) return DIDNTOPEN;

    FILE * fp2 = fopen("days.txt", "w");
    if (fp2 == NULL) {fclose(fp1); return DIDNTOPEN;}

    int buf[3] = {0, 0, 0};
    char * day[7] = {"tue", "wed", "thu", "fri", "sat", "sun", "mon"};
    size_t i = 0;
    int c;
    while ((c = fgetc(fp1)) != EOF)
    {
        if (c >= '0' && c <= '9') {
            buf[i] *= 10;
            buf[i] += c - '0';
        }
        else if (c == '/') {
            i++;
            if (i > 2) {fclose(fp1); fclose(fp2); return BADUSERINPUT;}
        }
        else if (c == '\n') {
            if (i != 2) {fclose(fp1); fclose(fp2); return BADUSERINPUT;}
            if (buf[2] / 100 == 0) buf[2] += 2000;
            int res = get_day(buf[2], buf[0], buf[1]);
            fprintf(fp2, "%d/%d/%d - %s\n", buf[2], buf[0], buf[1], day[res]);

            buf[0] = buf[1] = buf[2] = 0;
            i = 0;
        }
        else {fclose(fp1); fclose(fp2); return BADUSERINPUT;}
    }
    if (i != 2) {fclose(fp1); fclose(fp2); return BADUSERINPUT;}
    if (buf[2] / 100 == 0) buf[2] += 2000;
    int res = get_day(buf[2], buf[0], buf[1]);
    fprintf(fp2, "%d/%d/%d - %s\n", buf[2], buf[0], buf[1], day[res]);
    fclose(fp1);
    fclose(fp2); 
    return OK;
}

int main(int argc, char *argv[]) {

    if (argc == 3 && strcmp(argv[1], "-n") == 0) {
        int n = atoi(argv[2]);
        if (n == 1) calculator_cycle();
        else if (n == 2) encrypt("toencr.txt");
        else if (n == 3) decrypt("encrypt.txt");
        else if (n == 4) write_date("dates.txt");
        else printf("no such task\n");
        return 0;
    }

    int choice;
    while (1) {
        printf("\n1 - calc\n2 - encrypt\n3 - decrypt\n4 - dates\n0 - close\n> ");
        if (scanf("%d", &choice) != 1) {
            printf("try again\n");
            while (getchar() != '\n'); // очистить буфер
            continue;
        }
        if (choice == 0) break;
        if (choice == 1) calculator_cycle();
        else if (choice == 2) encrypt("toencr.txt");
        else if (choice == 3) decrypt("encrypt.txt");
        else if (choice == 4) write_date("dates.txt");
        else printf("no such task\n");
    }
    return 0;
}
