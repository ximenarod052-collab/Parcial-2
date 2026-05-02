#include <iostream>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <string>

using namespace std;

// Handles globales
SQLHENV hEnv;
SQLHDBC hDbc;
SQLHSTMT hStmt;

// ================= CONEXION =================
bool conectar() {
    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv);
    SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);
    SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc);

    SQLCHAR connStr[] =
        "DRIVER={MySQL ODBC 9.7 Unicode Driver};"
        "SERVER=localhost;"
        "DATABASE=universidad;"
        "USER=root;"
        "PASSWORD=20052009;";

    SQLRETURN ret = SQLDriverConnect(hDbc, NULL, connStr, SQL_NTS, NULL, 0, NULL, SQL_DRIVER_COMPLETE);

    if (SQL_SUCCEEDED(ret)) {
        cout << "Conexion exitosa\n";
        return true;
    } else {
        cout << "Error de conexion\n";
        return false;
    }
}

// ================= EJECUTAR =================
void ejecutar(string query) {
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);

    SQLRETURN ret = SQLExecDirect(hStmt, (SQLCHAR*)query.c_str(), SQL_NTS);

    if (!SQL_SUCCEEDED(ret)) {
        cout << "Error en la consulta SQL\n";
    } else {
        cout << "Operacion realizada correctamente\n";
    }

    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
}

// ================= ALUMNOS =================
void insertarAlumno() {
    string n, a, c;

    cin.ignore();

    cout << "Nombres: ";
    getline(cin, n);

    cout << "Apellidos: ";
    getline(cin, a);

    cout << "Carnet: ";
    getline(cin, c);

    ejecutar("INSERT INTO alumnos(nombres,apellidos,carnet) VALUES('" + n + "','" + a + "','" + c + "')");
}

void listarAlumnos() {
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);

    SQLExecDirect(hStmt, (SQLCHAR*)"SELECT * FROM alumnos", SQL_NTS);

    SQLINTEGER id;
    SQLCHAR n[100], a[100], c[50];

    cout << "\n--- ALUMNOS ---\n";

    while (SQLFetch(hStmt) == SQL_SUCCESS) {
        SQLGetData(hStmt, 1, SQL_C_LONG, &id, 0, NULL);
        SQLGetData(hStmt, 2, SQL_C_CHAR, n, sizeof(n), NULL);
        SQLGetData(hStmt, 3, SQL_C_CHAR, a, sizeof(a), NULL);
        SQLGetData(hStmt, 4, SQL_C_CHAR, c, sizeof(c), NULL);

        cout << id << " | " << n << " " << a << " | " << c << endl;
    }

    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
}

void actualizarAlumno() {
    int id;
    string n, a, c;

    cout << "ID: ";
    cin >> id;

    cin.ignore();

    cout << "Nuevo nombre: ";
    getline(cin, n);

    cout << "Nuevo apellido: ";
    getline(cin, a);

    cout << "Nuevo carnet: ";
    getline(cin, c);

    ejecutar("UPDATE alumnos SET nombres='" + n + "', apellidos='" + a + "', carnet='" + c + "' WHERE id=" + to_string(id));
}

void eliminarAlumno() {
    int id;
    cout << "ID: ";
    cin >> id;

    ejecutar("DELETE FROM alumnos WHERE id=" + to_string(id));
}

// ================= CURSOS =================
void insertarCurso() {
    string n, c;

    cin.ignore();

    cout << "Nombre: ";
    getline(cin, n);

    cout << "Codigo: ";
    getline(cin, c);

    ejecutar("INSERT INTO cursos(nombre,codigo) VALUES('" + n + "','" + c + "')");
}

void listarCursos() {
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);
    SQLExecDirect(hStmt, (SQLCHAR*)"SELECT * FROM cursos", SQL_NTS);

    SQLINTEGER id;
    SQLCHAR n[100], c[50];

    cout << "\n--- CURSOS ---\n";

    while (SQLFetch(hStmt) == SQL_SUCCESS) {
        SQLGetData(hStmt, 1, SQL_C_LONG, &id, 0, NULL);
        SQLGetData(hStmt, 2, SQL_C_CHAR, n, sizeof(n), NULL);
        SQLGetData(hStmt, 3, SQL_C_CHAR, c, sizeof(c), NULL);

        cout << id << " | " << n << " | " << c << endl;
    }

    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
}

void eliminarCurso() {
    int id;
    cout << "ID: ";
    cin >> id;

    ejecutar("DELETE FROM cursos WHERE id=" + to_string(id));
}

// ================= SECCIONES =================
void insertarSeccion() {
    string n, j;

    cin.ignore();

    cout << "Nombre: ";
    getline(cin, n);

    cout << "Jornada: ";
    getline(cin, j);

    ejecutar("INSERT INTO secciones(nombre,jornada) VALUES('" + n + "','" + j + "')");
}

void listarSecciones() {
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);
    SQLExecDirect(hStmt, (SQLCHAR*)"SELECT * FROM secciones", SQL_NTS);

    SQLINTEGER id;
    SQLCHAR n[100], j[50];

    cout << "\n--- SECCIONES ---\n";

    while (SQLFetch(hStmt) == SQL_SUCCESS) {
        SQLGetData(hStmt, 1, SQL_C_LONG, &id, 0, NULL);
        SQLGetData(hStmt, 2, SQL_C_CHAR, n, sizeof(n), NULL);
        SQLGetData(hStmt, 3, SQL_C_CHAR, j, sizeof(j), NULL);

        cout << id << " | " << n << " | " << j << endl;
    }

    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
}

// ================= RELACIONES =================
void asignarCurso() {
    int a, c;
    cout << "ID alumno: ";
    cin >> a;
    cout << "ID curso: ";
    cin >> c;

    ejecutar("INSERT INTO alumnos_cursos(alumno_id,curso_id) VALUES(" + to_string(a) + "," + to_string(c) + ")");
}

void asignarSeccion() {
    int a, s;
    cout << "ID alumno: ";
    cin >> a;
    cout << "ID seccion: ";
    cin >> s;

    ejecutar("INSERT INTO alumnos_seccion(alumno_id,seccion_id) VALUES(" + to_string(a) + "," + to_string(s) + ")");
}

// ================= MENUS =================
void menuAlumnos() {
    int op;
    do {
        cout << "\n===== MODULO ALUMNOS =====\n";
        cout << "1. Listar\n2. Grabar\n3. Modificar\n4. Eliminar\n5. Regresar\n";
        cin >> op;

        switch (op) {
            case 1: listarAlumnos(); break;
            case 2: insertarAlumno(); break;
            case 3: actualizarAlumno(); break;
            case 4: eliminarAlumno(); break;
        }

    } while (op != 5);
}

void menuCursos() {
    int op;
    do {
        cout << "\n===== MODULO CURSOS =====\n";
        cout << "1. Listar\n2. Grabar\n3. Eliminar\n4. Regresar\n";
        cin >> op;

        switch (op) {
            case 1: listarCursos(); break;
            case 2: insertarCurso(); break;
            case 3: eliminarCurso(); break;
        }

    } while (op != 4);
}

void menuSecciones() {
    int op;
    do {
        cout << "\n===== MODULO SECCIONES =====\n";
        cout << "1. Listar\n2. Grabar\n3. Regresar\n";
        cin >> op;

        switch (op) {
            case 1: listarSecciones(); break;
            case 2: insertarSeccion(); break;
        }

    } while (op != 3);
}

// ================= MAIN =================
int main() {
    if (conectar()) {
        int op;
        do {
            cout << "\n===== UNIVERSIDAD =====\n";
            cout << "1. Alumnos\n2. Cursos\n3. Secciones\n4. Asignar Curso\n5. Asignar Seccion\n6. Salir\n";
            cin >> op;

            switch (op) {
                case 1: menuAlumnos(); break;
                case 2: menuCursos(); break;
                case 3: menuSecciones(); break;
                case 4: asignarCurso(); break;
                case 5: asignarSeccion(); break;
            }

        } while (op != 6);
    }

    SQLDisconnect(hDbc);
    SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
    SQLFreeHandle(SQL_HANDLE_ENV, hEnv);

    return 0;
}