# IAM Portal - Learning Project

A simple Identity and Access Management (IAM) portal built with Go backend, C/C++ utilities, SQLite database, and HTML/CSS/JS frontend.

## Project Structure

```
iam-portal/
├── main.go                 # Go backend server
├── auth.c                  # C authentication functions
├── auth.h                  # C authentication header
├── DatabaseManager.cpp     # C++ database wrapper
├── index.html             # Frontend UI
├── iam.db                 # SQLite database (auto-created)
├── static/                # Static files directory
├── REQUIREMENTS.txt       # Dependencies
└── README.md             # This file
```

## Installation

### 1. Install Dependencies

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install golang-go gcc g++ sqlite3 libsqlite3-dev git
```

**macOS:**
```bash
brew install go gcc sqlite3 git
```

**Windows:**
- Install Go: https://golang.org/dl/
- Install MinGW: https://mingw-w64.org/

### 2. Install Go SQLite3 Driver

```bash
go get github.com/mattn/go-sqlite3
```

## How to Run

### 1. Create Project Directory

```bash
mkdir iam-portal
cd iam-portal
```

### 2. Add All Files

Copy all project files (main.go, auth.c, auth.h, DatabaseManager.cpp, index.html) to the project directory.

### 3. Create Static Directory

```bash
mkdir static
cp index.html static/
```

### 4. Initialize Go Module (if needed)

```bash
go mod init iam-portal
go get github.com/mattn/go-sqlite3
```

### 5. Build and Run

**Linux/macOS:**
```bash
go run main.go
```

**Windows (PowerShell):**
```powershell
go run main.go
```

The server will start on `http://localhost:8080`

### 6. Access the Portal

Open your web browser and navigate to:
```
http://localhost:8080
```

## Default Credentials

The database is auto-populated with default users. Use the UI to create new credentials.

## Features

- **User Authentication**: Login system with role-based access
- **User Management**: Create, view, and delete users
- **Role-Based Access Control (RBAC)**: Admin, User, Guest roles
- **Permissions Management**: View and manage role permissions
- **Audit Logging**: Track user activities
- **Dashboard**: Statistics and recent activities
- **Responsive UI**: Works on desktop and mobile

## API Endpoints

### Authentication
- `POST /api/login` - Login with credentials

### Users
- `GET /api/users` - Get all users
- `POST /api/users` - Create new user
- `DELETE /api/users/{id}` - Delete user

### Permissions
- `GET /api/permissions?role={role}` - Get permissions for a role

### Audit
- `GET /api/audit` - Get audit logs

## Roles and Permissions

### Admin
- read, write, delete, manage_users

### User
- read, write

### Guest
- read

## Database Schema

### users
- id (INTEGER PRIMARY KEY)
- username (TEXT UNIQUE)
- email (TEXT UNIQUE)
- password (TEXT)
- role (TEXT)
- status (TEXT)
- created_at (DATETIME)

### permissions
- id (INTEGER PRIMARY KEY)
- role (TEXT)
- permission (TEXT)
- created_at (DATETIME)

### audit_logs
- id (INTEGER PRIMARY KEY)
- user_id (INTEGER)
- action (TEXT)
- details (TEXT)
- created_at (DATETIME)

## Code Components

### Go Backend (main.go)
- HTTP server with REST API
- SQLite3 database integration
- Request handling and routing
- CORS support

### C Module (auth.c)
- Password hashing
- Email validation
- Username validation
- Password strength validation
- Permission checking

### C++ Module (DatabaseManager.cpp)
- Database connection management
- Query execution
- User CRUD operations
- Audit logging
- Permission management

### Frontend (index.html)
- Single-page application
- Login interface
- Dashboard with statistics
- User management interface
- Permissions viewer
- Audit log viewer

## Security Notes

This is a learning project. For production:
1. Use bcrypt for password hashing instead of simple hash
2. Implement proper JWT token authentication
3. Use HTTPS/TLS
4. Validate all inputs server-side
5. Implement CSRF protection
6. Use prepared statements for SQL queries
7. Add rate limiting

## Troubleshooting

**Port already in use:**
```bash
# Change port in main.go (line: http.ListenAndServe(":8080", nil))
```

**Database locked error:**
- Delete iam.db and restart
- Ensure only one instance is running

**Go package error:**
```bash
go mod tidy
go get -u github.com/mattn/go-sqlite3
```

## Development Notes

- The simple hash function is for learning only
- CORS is enabled for development
- Database uses SQLite (file-based)
- Frontend is vanilla JavaScript (no frameworks)

## License

MIT - Learning Project
