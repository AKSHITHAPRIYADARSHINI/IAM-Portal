#ifndef AUTH_H
#define AUTH_H

typedef struct {
    int user_id;
    char username[100];
    char email[100];
    char role[20];
} AuthUser;

// Function declarations
unsigned int hash_password(const char* password);
int validate_email(const char* email);
int validate_username(const char* username);
int validate_password(const char* password);
int create_user(const char* username, const char* email, const char* password, const char* role);
int authenticate_user(const char* username, const char* password);
int check_permission(const char* role, const char* permission);

#endif
