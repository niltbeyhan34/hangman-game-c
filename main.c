#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

void drawHangman(int lives)
{
    switch(lives)
    {
        case 6:
            printf(" +---+\n");
            printf(" |   |\n");
            printf("     |\n");
            printf("     |\n");
            printf("     |\n");
            printf("======\n");
            break;

        case 5:
            printf(" +---+\n");
            printf(" |   |\n");
            printf(" O   |\n");
            printf("     |\n");
            printf("     |\n");
            printf("======\n");
            break;

        case 4:
            printf(" +---+\n");
            printf(" |   |\n");
            printf(" O   |\n");
            printf(" |   |\n");
            printf("     |\n");
            printf("======\n");
            break;

        case 3:
            printf(" +---+\n");
            printf(" |   |\n");
            printf(" O   |\n");
            printf("/|   |\n");
            printf("     |\n");
            printf("======\n");
            break;

        case 2:
            printf(" +---+\n");
            printf(" |   |\n");
            printf(" O   |\n");
            printf("/|\\  |\n");
            printf("     |\n");
            printf("======\n");
            break;

        case 1:
            printf(" +---+\n");
            printf(" |   |\n");
            printf(" O   |\n");
            printf("/|\\  |\n");
            printf("/    |\n");
            printf("======\n");
            break;

        case 0:
            printf(" +---+\n");
            printf(" |   |\n");
            printf(" O   |\n");
            printf("/|\\  |\n");
            printf("/ \\  |\n");
            printf("======\n");
            break;
    }
}

int main()
{
        printf("=================================\n");
        printf("       HANGMAN GAME\n");
        printf("=================================\n");

    char *words[] = {
    "computer",
    "program",
    "engineer",
    "keyboard",
    "internet",
    "pointer",
    "function",
    "variable",
    "compiler",
    "github"
    };

int wordCount = 10;

srand(time(NULL));
int randomIndex = rand() % wordCount;
char *secretWord = words[randomIndex];

int length = strlen(secretWord);
char hiddenWord[length + 1];
for (int i = 0; i < length; i++)
{
    hiddenWord[i] = '_';
}
hiddenWord[length] = '\0';

int lives = 6;

char guessedLetters[26];
int guessedCount = 0;

char input[100];
char guess;

while(lives > 0)
{
    drawHangman(lives);
    printf("Can: ");

    for(int i = 0; i < lives; i++)
    {
        printf("❤️ ");
    }

    printf("\n");

    printf("\nKelime: ");

    for(int i = 0; i < length; i++)
    {
        printf("%c ", hiddenWord[i]);
    }

    printf("\n");

    printf("Harf veya kelime gir: ");
    scanf("%99s", input);

    for(int i = 0; input[i] != '\0'; i++)
    {
        input[i] = tolower(input[i]);
    }

    if(strlen(input) > 1)
    {
        if(strcmp(input, secretWord) == 0)
        {
            printf("\nTebrikler! Kelimeyi dogru bildiniz!\n");
            break;
        }
        else
        {
            lives--;
            printf("Yanlis kelime tahmini! Kalan can: %d\n", lives);
            continue;
        }
    }

    guess = tolower(input[0]);

    int alreadyGuessed = 0;

    for(int i = 0; i < guessedCount; i++)
    {
        if(guessedLetters[i] == guess)
        {
            alreadyGuessed = 1;
            break;
        }
    }

    if(alreadyGuessed)
    {
        printf("Bu harfi zaten girdiniz!\n");
        continue;
    }

    guessedLetters[guessedCount] = guess;
    guessedCount++;

    int found = 0;

    for(int i = 0; i < length; i++)
    {
        if(secretWord[i] == guess)
        {
            hiddenWord[i] = guess;
            found = 1;
        }
    }

    if(found == 1)
    {
        printf("✓ Dogru tahmin!\n");
    }
    else
    {
        lives--;
        printf("✗ Yanlis tahmin! Kalan can: %d\n", lives);
    }

    if(strcmp(secretWord, hiddenWord) == 0)
    {
        printf("\nTebrikler! Kazandiniz!\n");
        printf("Kelime: %s\n", secretWord);
        break;
    }
}
if(lives == 0)
{
    drawHangman(lives);
    printf("\nKaybettiniz!\n");
    printf("Kelime: %s\n", secretWord);
}

return 0;

}