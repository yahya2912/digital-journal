#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 512

char questions[] = "Have i done something special today?|What new knowledge have i acquired today that would help me in my upcoming days?|What bad habit have i tried to eliminate today?|What has been dominating my mind today?|What did i find strange today?";

void clear_buffer(char *buffer)
{
	memset(buffer, 0, SIZE);
}

void ask_question(FILE *journal_file, int index)
{	
	printf("Question: ");
	while(questions[index] != '|' && questions[index] != '\0')
	{
		printf("%c", questions[index]);
		fprintf(journal_file, "%c", questions[index]);
		index++;
	}	
	printf("\n");
	fprintf(journal_file, "\n");
}

int count_questions() 
{
    int index = 0;
    int count = 1;
    
    while(questions[index] != '\0')
    {
        if (questions[index] == '|')
        {
            count++;
        }
        index++;
    }
    return count;

}

/* Reads the user answer and stores it in the given file */
void answer_question(FILE *journal_file)
{
	char buffer[SIZE];
	clear_buffer(buffer);
	
	fgets(buffer, SIZE, stdin);	
	
	printf("You answered: %s\n", buffer);
	fprintf(journal_file, "You answered: %s\n\n", buffer);
}

void store_time(FILE *journal_file)
{
	time_t time_value = time(NULL);
	char *time_str = ctime(&time_value);
	fprintf(journal_file, "Time: %s\n", time_str);
}



int main(int argc, char *argv[])
{
    // How many questions are there?
    int question_count = count_questions();

	FILE *journal_file = fopen("./journal.log", "a");
	
	if (!journal_file)
	{
		perror("fopen");
		return 1;
	}
	
	// Store the time 
	store_time(journal_file);
	
	int idx = 0;
	
    // Ask questions
    for (int i = 0; i < question_count; ++i)
    {
		ask_question(journal_file, idx);
		answer_question(journal_file);
		
		while (questions[idx] != '|' && questions[idx] != '\0')
			idx++;
		idx++; // skip the '|'
	}
	
	fclose(journal_file);	
	return 0;
}
