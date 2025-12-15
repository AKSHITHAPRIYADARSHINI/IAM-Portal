#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_USERNAME 100
#define MAX_PASSWORD 100
#define MAX_EMAIL 100

typedef struct {
    int user_id;
    char username[MAX_USERNAME];
    char email[MAX_EMAIL];
    char role[20];
} AuthUser;

// Simple hash function for learning purposes
unsigned int hash_password(const char* password) {
    unsigned int hash = 0;
    int len = strlen(password);
    
    for (int i = 0; i < len; i++) {
        hash = ((hash << 5) + hash) + (unsigned char)password[i];
    }
    
    return hash;
}

// Validate email format
int validate_email(const char* email) {
    int at_count = 0;
    int dot_count = 0;
    
    for (int i = 0; email[i] != '\0'; i++) {
        if (email[i] == '@') at_count++;
        if (email[i] == '.') dot_count++;
    }
    
    return (at_count == 1 && dot_count >= 1) ? 1 : 0;
}

// Validate username (alphanumeric and underscore only)
int validate_username(const char* username) {
    if (strlen(username) < 3 || strlen(username) > 20) {
        return 0;
    }
    
    for (int i = 0; username[i] != '\0'; i++) {
        if (!isalnum(username[i]) && username[i] != '_') {
            return 0;
        }
    }
    
    return 1;
}

// Validate password strength
int validate_password(const char* password) {
    if (strlen(password) < 6) {
        return 0;
    }
    
    int has_upper = 0, has_lower = 0, has_digit = 0;
    
    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) has_upper = 1;
        if (islower(password[i])) has_lower = 1;
        if (isdigit(password[i])) has_digit = 1;
    }
    
    return (has_upper && has_lower && has_digit) ? 1 : 0;
}

// Create new user
int create_user(const char* username, const char* email, const char* password, const char* role) {
    if (!validate_username(username)) {
        printf("Invalid username format\n");
        return 0;
    }
    
    if (!validate_email(email)) {
        printf("Invalid email format\n");
        return 0;
    }
    
    if (!validate_password(password)) {
        printf("Password must be at least 6 characters with uppercase, lowercase, and digit\n");
        return 0;
    }
    
    return 1;
}

// Authenticate user
int authenticate_user(const char* username, const char* password) {
    if (strlen(username) == 0 || strlen(password) == 0) {
        return 0;
    }
    
    return 1;
}

// Check user permission
int check_permission(const char* role, const char* permission) {
    if (strcmp(role, "admin") == 0) {
        return 1;
    }
    
    if (strcmp(role, "user") == 0) {
        if (strcmp(permission, "read") == 0 || strcmp(permission, "write") == 0) {
            return 1;
        }
    }
    
    if (strcmp(role, "guest") == 0) {
        if (strcmp(permission, "read") == 0) {
            return 1;
        }
    }
    
    return 0;
}
