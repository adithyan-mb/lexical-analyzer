#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<limits.h>
#include<string.h>

int line_count=1;
int curly_count=0;
int bracket_count=0;
int square_bracket_count=0;

int double_quote_count=0;

int single_quote_count=0;


char * keywords[] = { "auto", "break", "case", "char", "const", "continue", "default", "do","double", "else", "enum", "extern", "float", "for", "goto", "if",
    "int", "long", "register", "return", "short", "signed", "sizeof", "static", "struct", "switch", "typedef", "union", "unsigned", "void", "volatile", "while",NULL
};


char operators[] = {'+', '-', '*', '/', '%','=', '<', '>','!', '&', '|', '^', '~','?', ':','\0'};

char symbols[]={'(', ')' , '{', '}', '[', ']',';',',','\0'};
char buffer[50]={0};


enum type
{
  preprocessor,
  comment,
  identifier,
  keyword,
  digit,
  floating,
  string,
  character,
  operator,
  symbol,
  unknown
};


enum type  check_preprocessor(FILE * fptr)
{
     char ch;
   while((ch=fgetc(fptr))!='\n');
        
          return preprocessor;
}

enum type check_comment(FILE* fptr)
{

    char ch=fgetc(fptr);
   
    if(ch=='/')
    {
         
          while((ch=fgetc(fptr))!='\n');
        
          return unknown;

    }

    
    else
        ungetc(ch,fptr);
}


enum type check_keyword_identifier(FILE * fptr)
{
           char ch;
           int index=0;
           while(isalnum(ch=fgetc(fptr)) || ch=='_' )
           {
             buffer[index]=ch;
             index++;
           }

             ungetc(ch, fptr);

           int i=0;
           int flag=0;
           while(keywords[i]!=NULL)
            {
               if( strcmp(keywords[i],buffer)==0)
                  {
                    flag=1;
                    break;
                  }

              i++;
            }  

            if(flag==1)
               return keyword;
               else
                 return identifier;

  
}

enum type check_digit_float(FILE *fptr)
{
           int ch;
           int dot_flag=0;
           int index=0;
          
           while(isdigit(ch=fgetc(fptr))|| ch=='.' )
           {
               if(ch=='.')
                  dot_flag++;
                  
                  buffer[index]=ch;
                  if(buffer[0]=='0')
             index++;
           }

           if(dot_flag==1)
           {
              if(isalpha(ch))
              {
                   if(ch=='f')
                       buffer[index]=ch;
                    else
                     {
                       printf("\n Invalid float value ");
                       exit(0);

                     }

              }
              
           }
          ungetc(ch, fptr);

          if(dot_flag==1)
            return floating;

          if(dot_flag==0)
          return digit;

          if(dot_flag>1)
            return unknown;

}

enum type check_string(FILE* fptr)
 {

                
                int index=0;
                buffer[index]='"';
                index++;
                char ch;
                while((ch=fgetc(fptr))!='"')
                {
                     buffer[index]=ch;
                     index++;
                }
                buffer[index]='"';
                return string;
               
 }
 
enum type check_character_literal(FILE* fptr)
 {

                
                int index=0;
                buffer[index]='\'';
                single_quote_count=!single_quote_count;
                index++;
                char ch;
                while((ch=fgetc(fptr))!='\'')
                {
                     buffer[index]=ch;
                     index++;
                }
                single_quote_count=!single_quote_count;
                buffer[index]='\'';
                return character;
               
 }
  
enum type check_operator_or_symbol(FILE* fptr,char ch)
{

        
          buffer[0]=ch;          
          int symbol_flag=0;

          int single_operator=0;
          int double_char_operator=0;

              
          for(int i=0;symbols[i]!='\0';i++)
          {
               if(ch==symbols[i])
                {
                    symbol_flag=1;
                    if(ch=='[' ||ch==']')
                    {
                         square_bracket_count=!square_bracket_count;
                         
                    }
                       
                        else if(ch=='(' ||ch==')')
                        {
                           bracket_count=!bracket_count;
                          

                        }
                           
                            else if(ch=='{' ||ch=='}')
                            {
                                  curly_count=!curly_count;
                                 
                            }
                                
                    break;
                }
          }
           for(int i=0;operators[i]!='\0';i++)
          {
               if(ch==operators[i])
                {
                    single_operator=1;
                    break;
                }
          }

          if(symbol_flag)
            return symbol;

            if(single_operator)
            {
                 char ch;
                 ch=fgetc(fptr);
                 for(int i=0;operators[i]!='\0';i++)
                  {
                      if(ch==operators[i])
                        {
                           double_char_operator=1;
                            break;
                        }
                  }

                  if(double_char_operator==1)
                  {
                    buffer[1]=ch;
                    return operator;
                  }

                  else
                   ungetc(ch,fptr);


                 return operator;

            }
          
          else
            return unknown;
          
        

}
enum type generate_token(FILE * fptr)
{
  int ch;
    while (isspace(ch=fgetc(fptr)))
    {
        if(ch=='\n')
         line_count++;
    } 

   

    // if(ch=='/')
    // {
    //    return check_comment(fptr);
    // }
    // if(ch=='#')
    // {
    //    return check_preprocessor(fptr);
    // }
    if(isalpha(ch) || ch=='_')
    {
      ungetc(ch, fptr);
      return check_keyword_identifier(fptr);  
    }
               
    if(isdigit(ch))
    {
       ungetc(ch, fptr);
       return check_digit_float(fptr);

    }
    if(ch=='"')
    {
     
        return check_string(fptr);

    }
    if(ch=='\'')
    {
     
        return check_character_literal(fptr);

    }
    
    else
    {
       

        return check_operator_or_symbol(fptr,ch);
    }
      


}
int main()
{
  FILE *fptr=fopen("sample.c","r");
  fseek(fptr,0,SEEK_SET);
  if(fptr==NULL)
  {
    perror("no file found");
    return -1;
  }

  printf("%-20s %-15s\n", "TOKEN", "TYPE");
  int ch;
  while((ch=fgetc(fptr))!=EOF)
  {
     

      fseek(fptr,-1,SEEK_CUR);
      memset(buffer,0,sizeof(buffer));
      enum type switch_case=generate_token(fptr);
    
      switch (switch_case)
      {
        case comment:printf("%-20s %-15s\n","//","comment");
                    break;
        case preprocessor:printf("%-20s %-15s\n","#","preprocessor");
                    break;
        case keyword:printf("%-20s %-15s\n",buffer,"keyword");
                    break;
        case identifier:printf("%-20s %-15s\n",buffer,"identifier");
                    break;
        case digit:printf("%-20s %-15s\n",buffer,"digit");
                    break;
        case floating:printf("%-20s %-15s\n",buffer,"floating");
                    break;
        case string:printf("%-20s %-15s\n",buffer,"string");
                    break;
        case character:printf("%-20s %-15s\n",buffer,"character");
                    break;
        case symbol:printf("%-20s %-15s\n",buffer,"symbol");
                    break;
        case operator:printf("%-20s %-15s\n",buffer,"operator");
                    break;
        
       
      
      
      
      }
        

  }

  if(curly_count || bracket_count|| square_bracket_count)
  {
      if(curly_count)
          printf("\n } : missing  ");
       if(square_bracket_count)
          printf("\n ] : missing  ");
        if(bracket_count)
          printf("\n ) : missing  ");
  }
 

  printf("line count %d:",line_count);
    return 0;
}