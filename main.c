#include <stdio.h>
#include <gmp.h>
#include <stdlib.h>
#include <time.h>

#define TEXTINPUT 10000

// RSA Decryption: M = C^d mod n
void RSA_DECIPHER(mpz_t cipher, mpz_t d, mpz_t n)
{
    mpz_t result;
    mpz_init(result);

    // Modular exponentiation: result = cipher^d mod n
    mpz_powm(result, cipher, d, n);

    // Convert ASCII values back to text
    char decrypted_text[TEXTINPUT];
    mpz_get_str(decrypted_text, 10, result);//**

    // Decode ASCII string to plain text
    char plain_text[TEXTINPUT];
    int i = 0, j = 0;
    while (decrypted_text[i] != '\0')
    {
        char temp[4] = {decrypted_text[i], decrypted_text[i + 1], decrypted_text[i + 2], '\0'};
        plain_text[j] = atoi(temp); // Convert 3-digit ASCII value to a character
        i += 3;
        j++;
    }

    plain_text[j] = '\0'; // Null-terminate the string
    FILE *decrypted = fopen("result.log","a");
    gmp_fprintf(decrypted,"Decrypted Text = %Zd \n For the following values \n",plain_text);
    gmp_fprintf(decrypted,"n = %Zd\n Private key = %Zd\n Cipher Text = %Zd \n",n,d,cipher);
    fclose(decrypted);
    printf("Decrypted Text: %s\n", plain_text);

    // Clear mpz_t variables
    mpz_clear(result);
}

void LOG_DECRYPTED()
{
    
}

int main()
{
    mpz_t n, d, cipher;
    mpz_init(n);
    mpz_init(d);
    mpz_init(cipher);

    // Input n, d, and ciphertext
    printf("Enter modulus n: ");
    gmp_scanf("%Zd", &n);

    printf("Enter private key d: ");
    gmp_scanf("%Zd", &d);

    printf("Enter ciphertext: ");
    gmp_scanf("%Zd", &cipher);

    // Perform RSA decryption
    RSA_DECIPHER(cipher, d, n);

    // Clear all mpz_t variables
    mpz_clear(n);
    mpz_clear(d);
    mpz_clear(cipher);

    return 0;
}
