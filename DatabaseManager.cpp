#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sqlite3.h>
#include <ctime>

using namespace std;

class DatabaseManager {
private:
    sqlite3* db;
    string dbPath;

public:
    DatabaseManager(string path) : dbPath(path), db(nullptr) {}

    ~DatabaseManager() {
        if (db) {
            sqlite3_close(db);
        }
    }

    bool connect() {
        int rc = sqlite3_open(dbPath.c_str(), &db);
        if (rc) {
            cerr << "Cannot open database: " << sqlite3_errmsg(db) << endl;
            return false;
        }
        cout << "Database connected successfully" << endl;
        return true;
    }

    bool executeQuery(const string& query) {
        char* errMsg = nullptr;
        int rc = sqlite3_exec(db, query.c_str(), nullptr, nullptr, &errMsg);
        
        if (rc != SQLITE_OK) {
            cerr << "SQL error: " << errMsg << endl;
            sqlite3_free(errMsg);
            return false;
        }
        
        return true;
    }

    vector<map<string, string>> selectQuery(const string& query) {
        vector<map<string, string>> results;
        sqlite3_stmt* stmt;
        
        if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                map<string, string> row;
                int colCount = sqlite3_column_count(stmt);
                
                for (int i = 0; i < colCount; i++) {
                    const char* colName = sqlite3_column_name(stmt, i);
                    const char* colValue = (const char*)sqlite3_column_text(stmt, i);
                    row[colName] = colValue ? colValue : "";
                }
                
                results.push_back(row);
            }
            sqlite3_finalize(stmt);
        }
        
        return results;
    }

    bool insertUser(const string& username, const string& email, 
                   const string& password, const string& role) {
        string query = "INSERT INTO users (username, email, password, role) VALUES ('" + 
                      username + "', '" + email + "', '" + password + "', '" + role + "');";
        return executeQuery(query);
    }

    bool deleteUser(int userId) {
        string query = "DELETE FROM users WHERE id = " + to_string(userId) + ";";
        return executeQuery(query);
    }

    bool updateUserRole(int userId, const string& newRole) {
        string query = "UPDATE users SET role = '" + newRole + "' WHERE id = " + to_string(userId) + ";";
        return executeQuery(query);
    }

    bool updateUserStatus(int userId, const string& status) {
        string query = "UPDATE users SET status = '" + status + "' WHERE id = " + to_string(userId) + ";";
        return executeQuery(query);
    }

    vector<map<string, string>> getUsers() {
        string query = "SELECT id, username, email, role, status, created_at FROM users;";
        return selectQuery(query);
    }

    vector<map<string, string>> getUserById(int userId) {
        string query = "SELECT * FROM users WHERE id = " + to_string(userId) + ";";
        return selectQuery(query);
    }

    vector<map<string, string>> getPermissions(const string& role) {
        string query = "SELECT permission FROM permissions WHERE role = '" + role + "';";
        return selectQuery(query);
    }

    bool insertAuditLog(int userId, const string& action, const string& details) {
        string query = "INSERT INTO audit_logs (user_id, action, details) VALUES (" + 
                      to_string(userId) + ", '" + action + "', '" + details + "');";
        return executeQuery(query);
    }

    vector<map<string, string>> getAuditLogs(int limit = 100) {
        string query = "SELECT * FROM audit_logs ORDER BY created_at DESC LIMIT " + to_string(limit) + ";";
        return selectQuery(query);
    }

    bool addPermission(const string& role, const string& permission) {
        string query = "INSERT OR IGNORE INTO permissions (role, permission) VALUES ('" + 
                      role + "', '" + permission + "');";
        return executeQuery(query);
    }

    bool removePermission(const string& role, const string& permission) {
        string query = "DELETE FROM permissions WHERE role = '" + role + "' AND permission = '" + permission + "';";
        return executeQuery(query);
    }

    sqlite3* getConnection() {
        return db;
    }
};
