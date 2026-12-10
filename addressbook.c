 #include<stdio.h>
#include<string.h>
 struct contact{
    char name[50];
    char phone[20];
    char email[50];
 };
 struct addressbook
 {
    int contact_count;
    struct contact contact[100];
 }book;
int validate_name(char name[])
{
    int i;
    for(i=0;name[i]!='\0';i++)
    {
    if(!(name[i]>='a'&&name[i]<='z'||name[i]>='A'&&name[i]<='Z'||name[i]=='.'||name[i]==' '))
    return 0;
   
    }
    return 1;
}

int validate_phone(char phone[])
{
    int i;
    for(i=0;phone[i]!='\0';i++)
    {
        if(!(phone[i]>='0' && phone[i]<='9'))
        return 0;
    }
    if(i!=10)
    return 0;
    return 1;
}
int validate_email(char email[])
{
    int i,at=0,dot=0,at_position=0,dot_position=0;
    for(i=0;email[i]!='\0';i++)
    {
        if(email[i]>='A'&&email[i]<='Z')
        return 0;
        if(email[i]=='@')
        {
        at++;
        at_position=i;
        
        }
        
        
        if(email[i]=='.')
        {
            dot++;
            dot_position=i;
        }
    }
        if(at != 1)
        return 0;
        else if(dot==0)
        return 0;
        else if(email[at_position+1]=='.')
        return 0;
        else if(at_position==0)
        return 0;
        else
        return 1;
    
    
}

 void create_contact(struct addressbook *book)
 {
    int n,p,e,i;
    while(1)
    {
    char str1[50];
    printf("Enter your name:");
    scanf(" %[^\n]",str1);
    n=validate_name(str1); 
    
    if(n==0)
    {
        printf("Invalid Input");
        continue;
    }  

    if(n!=0)
    {
    strcpy(book->contact[book->contact_count].name,str1) ;
    break;
    }
    }
    
    while(1)
    {
    int duplicatep=0;
    char str2[50];
    printf("Enter your phone number:");
    scanf(" %[^\n]",str2);
    p=validate_phone(str2);

    
    if(p==0)
    {
        printf("Invalid Input");
        continue; 
    }
    for(i=0;i<book->contact_count;i++)
    {
        if(strcmp(book->contact[i].phone,str2)==0)
        duplicatep++;
    }
    if(duplicatep!=0)
    {
        printf("Number already exists! Enter again.\n");
        continue;
    }
    if(p!=0)
    {
    strcpy(book->contact[book->contact_count].phone,str2);
    break;
    } 
}
    
    while(1)
    {
        int duplicatem=0;
     char str3[50];
    printf("Enter your email id:");
    scanf(" %[^\n]",str3);
    e=validate_email(str3);
    
    if(e==0)
    {
        printf("Invalid input");
        continue; 
    }
    for(i=0;i<book->contact_count;i++)
    {
        if(strcmp(book->contact[i].email,str3)==0)
        duplicatem++;
    }
    if(duplicatem!=0)
    {
        printf("Email already exists! Enter again\n");
        continue;
    }
    if(e!=0)
    {
        strcpy(book->contact[book->contact_count].email,str3);
        break;
    }
}
    book->contact_count++;
 }
 void list_contact(struct addressbook *book)
 {
    int i;
    for(i=0;i<book->contact_count;i++)
    {
    printf("\n");
    printf("%d. Name: %s  Phone: %s  Email: %s  \n",i+1,book->contact[i].name,book->contact[i].phone,book->contact[i].email);
    }
 }
void search_contact(struct addressbook *book)
{
    int search;
    printf("1.Search by name\n2.Search by phone number\n3.Search by email\nChoose the search option:");
    scanf("%d",&search);
    switch(search)
    {
    case 1:
    char word[40];
    int gotem=0;
    printf("Enter the name to be searched:");
    scanf(" %[^\n]",word);
    for(int i=0;i<book->contact_count;i++)
    {
    if(strstr(book->contact[i].name,word)!=NULL)
    {   
        printf("%d. Name=%s Phone :%s Email :%s",i+1,book->contact[i].name,book->contact[i].phone,book->contact[i].email);
        gotem++;
    }
    }
    if(gotem==0)
    printf("Name not found\n");
    break;

    case 2:
    char number[40];
    int found=0;
    printf("Enter the phone number to be searched:");
    scanf(" %[^\n]",number);
    for(int i=0;i<book->contact_count;i++)
    {
        if(strcmp(book->contact[i].phone,number)==0)
        {
            found=1;
            printf("Index:%d Phone number found: %s\n",i+1,number);
            printf("Name :%s\n",book->contact[i].name);
            printf("Email :%s\n",book->contact[i].email);
            break;
        }
    }
    if(found==0)
    {
        printf("Phone number not found\n");
    }
    break;

    case 3:
    char mail[50];
    int got=0;
    printf("Enter the email to be searched:");
    scanf(" %[^\n]",mail);
    for(int i=0;i<book->contact_count;i++)
    {
        if(strcmp(book->contact[i].email,mail)==0)
        {
            got=1;
            printf("Index:%d Email found: %s\n",i+1,mail);
            printf("Name :%s\n",book->contact[i].name);
            printf("Phone :%s\n",book->contact[i].phone);
            break;
        }
        
    }
    if(got==0)
    {
        printf("Email not found\n");
    }
    break;
    }
}

void edit_contact(struct addressbook *book)
{
    int edit,select,n,p,indexedit[100],name_found=0,num=1,new,n_n;
    char namez[50];

    char phonez[50];
    char mailz[50];
    int edit_check[100];
    int edit_check_count=0;
    printf("Choose what to edit \n1.Name\n2.Phone\n3.Email\nEnter your choice:\n");
    scanf("%d",&edit);
    switch(edit)
    {
        case 1:
        while(1)
        {
        printf("Enter the name to be edited:\n");
        scanf(" %[^\n]",namez);
        n=validate_name(namez);
        if(n==0)
        {
            printf("Invalid Input,Enter again\n");
            continue;
        }
   

    for(int i=0;i<book->contact_count;i++)
    {

        if(strstr(book->contact[i].name,namez)!=NULL)
        {
            printf("%d. Name=%s Phone=%s E-mail=%s\n",num,book->contact[i].name,book->contact[i].phone,book->contact[i].email);
            edit_check[edit_check_count]=i;
            num++;
            edit_check_count++;
            name_found++;
        }
    }
       if(name_found==0)
        {
            printf("\nName not found\n");
            continue;
        }
        do
        {        
        printf("\nSelect the index you want to edit\n");
        scanf("%d",&select);
        if(select <1 || select >edit_check_count)
        {
            printf("Invalid selection\n");
        }}while(select <1 || select >edit_check_count);
  
        if(select>=1 || select<edit_check_count)
        {
        do{
        printf("Enter new name: \n");
        scanf(" %[^\n]",namez);
        n_n=validate_name(namez);
        if(n_n==0)
        {
            printf("Invalid new name\n");
        }}while(n_n==0);
        if(n_n!=0)
        {
        new=edit_check[select-1];
        strcpy(book->contact[new].name,namez);
        break;
        }
    }
}
        break;
       
        case 2:
        int duplicate_p=0;
        while(1)
        {
        
    do
    {
    printf("Enter the number to be searched\n");
    scanf(" %[^\n]",phonez);
    p=validate_phone(phonez);
    if(p==0)
    {
    printf("Invalid Input,Enter again\n");
    }
    }while(p==0);
    int phone_found=0;
    for(int i=0;i<book->contact_count;i++)
    {
        if(strcmp(phonez,book->contact[i].phone)==0)
        {
            printf("%d. Name=%s Phone=%s E-mail=%s\n",num,book->contact[i].name,book->contact[i].phone,book->contact[i].email);
            phone_found=1;
            new=i;
        }
    }
    if(phone_found==0)
    {
    printf("Phone number doesnot exist\n");
    continue;
    }
    do
    {
    printf("Enter new number to be edited\n");
    scanf(" %[^\n]",phonez);
    p=validate_phone(phonez);
    if(p==0)
    {
    printf("Invalid Input,Enter again\n");
    }
    }while(p==0);
    for(int j=0;j<book->contact_count;j++)
    {
        if(strcmp(book->contact[j].phone,phonez)==0)
        duplicate_p++;
    }
    if(duplicate_p!=0)
    {
        printf("Number already exists! Enter again.\n");
        continue;
    }
    if(duplicate_p==0)
    {
        printf("Number edited successfully\n");
        strcpy(book->contact[new].phone,phonez);
        break;
    }
        }
        break;

        case 3:
        int m=0;
        int duplicate_m=0;
        while(1)
        {
    do
    {
    printf("Enter mail to be searched\n");
    scanf(" %[^\n]",mailz);
    m=validate_email(mailz);
    if(m==0)
    {
    printf("Invalid Mail,Enter again");
    }
    }while(m==0);
    int mail_found=0;
    for(int i=0;i<book->contact_count;i++)
    {
        if(strcmp(book->contact[i].email,mailz)==0)
        {
            printf("%d. Name=%s Phone=%s E-mail=%s\n",num,book->contact[i].name,book->contact[i].phone,book->contact[i].email);
            mail_found=1;
            new=i;
        }
    }
    if(mail_found==0)
    {
    printf("E-mail doesnot exist\n");
    continue;
    }
    do
    {
    printf("Enter new mail to be edited\n");
    scanf(" %[^\n]",mailz);
    m=validate_email(mailz);
    if(m==0)
    {
    printf("Invalid Input,Enter again\n");
    }
    }while(m==0);
    for(int j=0;j<book->contact_count;j++)
    {
        if(strcmp(book->contact[j].email,mailz)==0)
        duplicate_m++;
    }
    if(duplicate_m!=0)
    {
        printf("E-mail already exists! Enter again.\n");
        continue;
    }
    if(duplicate_m==0)
    {
        printf("E-mail edited successfully\n");
        strcpy(book->contact[new].email,mailz);
        break;
    }
        }
        break;
    }
}
void delete_contact(struct addressbook *book)
{
int count2=0,i;
int indexdelete[100];
char namez[50];
        int n,num=1;
        int edit_check[100];
        int exit_check=0;
        int edit_check_count=0,name_found=0;
printf("Search the contact details to be deleted:\n");
    list_contact(book);  
    int select; 
    do
    {
    printf("Enter which to delete \n1.Name\n2.Phone\n3.E-mail\n");
    scanf("%d",&select);
    if(select>3||select<1)
    {
        printf("Invalid input,Enter again");
    }
    }while(select>3||select<1);
    switch(select)
    {
        case 1:
        
        while(1)
        {
        printf("Enter the name to be deleted:\n");
        scanf(" %[^\n]",namez);
        n=validate_name(namez);
        if(n==0)
        {
            printf("Invalid Input,Enter again");
            continue;
        }
    
    
    for(int i=0;i<book->contact_count;i++)
    {

        if(strstr(book->contact[i].name,namez)!=NULL)
        {
            printf("%d. Name=%s Phone=%s E-mail=%s\n",num,book->contact[i].name,book->contact[i].phone,book->contact[i].email);
            edit_check[edit_check_count]=i;
            num++;
            edit_check_count++;
            name_found++;
        }
    }
        if(name_found==0)
        {
            printf("\nName not found\n");
            continue;
            
        }
        do
        {
        printf("\nSelect the index you want to delete\n");
        scanf("%d",&select);
        if(select <1 || select >edit_check_count)
        {
            printf("Invalid selection\n");
            break;
        }}while(select <1 || select >edit_check_count);
    if(select>=1&&select<=edit_check_count)
    {
    select=edit_check[select-1];
    for(i=select;i<book->contact_count-1;i++)
    {
        book->contact[i]=book->contact[i+1];
        exit_check++;
    }
    }   
    book->contact_count--;
    break;
}
    break;
    case 2:
        char phonez[50];
        int p;
        char phone_confirm;
        int phone_found=0;
        while(1)
        {
        printf("Enter the phone to be deleted:\n");
        scanf(" %[^\n]",phonez);
        n=validate_phone(phonez);
        if(n==0)
        {
            printf("Invalid Input,Enter again");
            continue;
        }
    int matched=-1;
    for(int i=0;i<book->contact_count;i++)
    {

        if(strcmp(book->contact[i].phone,phonez)==0)
        {
            printf("\n%d. Name=%s Phone=%s E-mail=%s",num,book->contact[i].name,book->contact[i].phone,book->contact[i].email);
            phone_found++;
            matched=i;
            break;
        }
    }
        if(phone_found==0)
        {
            printf("\nPhone not found\n");
            continue;
        }
        do
        {
        
    printf("\nAre you sure you want to delete (y/n)?]\n");
    scanf(" %c",&phone_confirm); 
    if(phone_confirm!='y' && phone_confirm !='Y')
    {
        printf("Deletion failed\n");
        break;
    }   
    }while(phone_confirm!='y' && phone_confirm !='Y');

    if(phone_confirm=='y' || phone_confirm =='Y')
    {
         book->contact_count--;
    for(i=matched;i<book->contact_count-1;i++)
    {
        book->contact[i]=book->contact[i+1];
        exit_check++;
    }
    }   

    break;
}
    break;
    case 3:
        char mailz[50];
        int m;
        char mail_confirm;
        int mail_found=0;
        while(1)
        {
        printf("Enter the mail to be deleted:\n");
        scanf(" %[^\n]",mailz);
        m=validate_email(mailz);
        if(m==0)
        {
            printf("Invalid Input,Enter again");
            continue;
        }
    int matched=-1;
    for(int i=0;i<book->contact_count;i++)
    {

        if(strcmp(book->contact[i].email,mailz)==0)
        {
            printf("\n%d. Name=%s Phone=%s E-mail=%s",num,book->contact[i].name,book->contact[i].phone,book->contact[i].email);
            mail_found++;
            matched=i;
            break;
        }
    }
        if(mail_found==0)
        {
            printf("\nMail not found\n");
            continue;
        }
        do
        {
      
    printf("\nAre you sure you want to delete (y/n)?]\n");
    scanf(" %c",&mail_confirm); 
    if(mail_confirm!='y' && mail_confirm !='Y')
    {
        printf("Deletion failed\n");
        break;
    }  
}while(mail_confirm!='y' && mail_confirm !='Y') ;
    if(mail_confirm=='y' || mail_confirm =='Y')
    {
        book->contact_count--;
    for(i=matched;i<book->contact_count-1;i++)
    {
        book->contact[i]=book->contact[i+1];
        exit_check++;
    }
    }   
     break;
}
    break;
    }

    }

void save_contact(struct addressbook *book)
{
    int i;
    FILE *fp;
    fp=fopen("addressbook.txt","w");
    for(i=0;i<book->contact_count;i++)
    {
    fprintf(fp,"%s,%s,%s\n",book->contact[i].name,book->contact[i].phone,book->contact[i].email);
    }
    fclose(fp);
}

 int main()
 {
struct addressbook book;
book.contact_count=0;
    FILE *fp;
    fp=fopen("addressbook.txt","r");
    if(fp!=NULL)
    {
       
    while(fscanf(fp,"%49[^,],%19[^,],%49[^\n]",
        book.contact[book.contact_count].name,
        book.contact[book.contact_count].phone,
        book.contact[book.contact_count].email)==3)
    {
        fscanf(fp,"\n");
        book.contact_count++;
    
    if(book.contact_count>=100)
    break;
    }
    fclose(fp);
}

    int option;
    while(1)
    {
    printf("Enter your choice:\n1.Create\n2.Search\n3.Edit\n4.Delete\n5.List\n6.Save\n7.Exit\nChoose the option:\n");
    scanf("%d",&option);
    if(option==7)
    break;
 switch(option)
 {
    case 1:
    create_contact(&book);
    break;
    case 5:
    list_contact(&book);
    break;
    case 2:
    search_contact(&book);
    break;
    case 4:
    delete_contact(&book);
    break;
    case 3:
    edit_contact(&book);
    break;
    case 6:
    save_contact(&book);
    break;
 }
}
 }
 