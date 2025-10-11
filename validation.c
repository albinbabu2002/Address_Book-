#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

int validate_name(char *name)
{
  int count = 0;
  int i = 0;
  while (name[i] != '\0')
  {
    if ((name[i] >= 'a' && name[i] <= 'z') || (name[i] >= 'A' && name[i] <= 'Z') || (name[i] == ' '))
    {
      count = 1;
    }

    else
    {
      count = 0;
      break;
    }

    i++;
  }

  if (count == 1)
  {
    return 0;
  }

  else
  {
    return 1;
  }
}

int validate_phone(char *phone)
{
  int i = 0;
  int count = 0;
  int len = strlen(phone);

  while (phone[i] != '\0')
  {
    if ((phone[i] >= '0' && phone[i] <= '9') && len == 10)
    {
      count = 1;
    }

    else
    {
      count = 0;
      break;
    }
    i++;
  }

  if (count)
  {
    return 0;
  }
  else
  {
    return 1;
  }
}

int validate_email(char *email)
{
  int i = 0;

  while (email[i] != '\0')
  {
    if ((email[i] >= 'a' && email[i] <= 'z') || (email[i] >= '0' && email[i] <= '9') || (email[i] == '@') || (email[i] == '.'))
    {
      if ((email[i] == '@') && (email[i + 1] == '.'))
      {
        return 1;
      }
    }
    i++;
  }

  if ((email[0] == '@') || (email[0] == '.') || ((email[0] >= '0') && email[0] <= '9'))
  {
    return 1;
  }

  char *res = strstr(email, ".com");

  if (res == NULL)
  {
    return 1;
  }

  if (*(res + 4) != '\0')
  {
    return 1;
  }

  return 0;
}