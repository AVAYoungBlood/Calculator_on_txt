#include <iostream>  
#include <conio.h>   

using namespace std;

const int KEY_STRELKA_MAL = 0;    
const int KEY_STRELKA_BOL = 224;  
const int KEY_UP = 72;          
const int KEY_DOWN = 80;        
const int KEY_ESCAPE = 27;       
const int KEY_ENTER = 13;        
const int SYMBOL_NOL = 48;      
int main() {
    setlocale(0, "");   
    int  position = 1;    
    bool escape = true; 
    while (escape) {
        system("cls"); 
        cout << "===== КАЛЬКУЛЯТОР =====" << endl;
        cout << "-----------------------" << endl;
        const char* menu[4] = {
            "1. Сумма",
            "2. Разность",
            "3. Умножение",
            "4. Выход"
        };
        for (int i = 0; i < 4; ++i) {
            cout << menu[i];
            if (position == i + 1) cout << "  <---";
            cout << endl;
        }
        int getkey = _getch(); 
        if (getkey == KEY_STRELKA_MAL || getkey == KEY_STRELKA_BOL) {
            getkey = _getch();
            if (getkey == KEY_UP) {
                position--;
                if (position < 1) position = 4; 
            }
            else if (getkey == KEY_DOWN) {
                position++;
                if (position > 4) position = 1;
            }
        }
        else if (getkey >= '1' && getkey <= '4') {
            position = getkey - SYMBOL_NOL; 
        }
        else if (getkey == KEY_ESCAPE) {
            escape = false; 
        }
        else if (getkey == KEY_ENTER) {
            char a[100] = "", b[100] = ""; // числа-СТРОКИ из файла
            int la = 0, lb = 0;            // их длины
            bool ok = false;               // флаг "числа корректны"
            int A[110] = { 0 }, B[110] = { 0 }; // числа в ВИДЕ МАССИВА ЦИФР
            int R[220] = { 0 };            // массив под результат
            int n = 0;                     // длина результата с запасом
            bool minus = false;            // получился ли отрицательный результат
            char sign = '+';               // символ операции для красивого вывода
            FILE* f = nullptr;
            if (position != 4) {
                bool fileExists = (fopen_s(&f, "input.txt", "r") == 0 && f != nullptr);
                if (!fileExists) {
                    // файла нет — создаём сами с двумя нулями и объясняем пользователю
                    cout << "Файл input.txt не найден - создаю его." << endl;
                    cout << "Впишите в него 2 числа (каждое с новой строки)." << endl;
                    if (fopen_s(&f, "input.txt", "w") == 0 && f) {
                        fprintf(f, "0\n0\n");
                        fclose(f);
                    }
                    a[0] = '0'; a[1] = 0; // подставляем нули, чтобы не падать
                    b[0] = '0'; b[1] = 0;
                }
                else {
                    fscanf_s(f, "%99s", a, 100); // читаем первое "слово" до пробела/строки
                    fscanf_s(f, "%99s", b, 100); // и второе
                    fclose(f);
                }
                while (a[la]) la++;   // длина первой строки (считаем символы до нуля)
                while (b[lb]) lb++;
                ok = (la >= 1 && la <= 50 && lb >= 1 && lb <= 50); // длина 1..50 цифр
                for (int i = 0; i < la; i++)                       // только цифры 0..9
                    if (a[i] < '0' || a[i] > '9') ok = false;
                for (int i = 0; i < lb; i++)
                    if (b[i] < '0' || b[i] > '9') ok = false;
                if (la > 1 && a[0] == '0') ok = false; // запрет ведущих нулей
                if (lb > 1 && b[0] == '0') ok = false;
                if (ok) {
                    for (int i = 0; i < la; i++) A[i] = a[la - 1 - i] - '0';
                    for (int i = 0; i < lb; i++) B[i] = b[lb - 1 - i] - '0';
                    n = la + lb + 1; 
                }
            }
            switch (position) {
            case 1: { 
                sign = '+';
                if (ok) {
                    int carry = 0; // перенос из прошлого разряда
                    for (int i = 0; i < n; i++) {
                        int s = A[i] + B[i] + carry;
                        R[i] = s / 10 == 0 ? s : s % 10; // цифра результата
                        carry = s / 10;                   // что уносим в старший разряд
                    }
                }
                break;
            }
            case 2: {
                sign = '-';
                if (ok) {
                    bool aLess = false;
                    if (la != lb) aLess = (la < lb); // где меньше цифр — то число меньше
                    else {
                        // длины равны: идём по строкам СЛЕВА направо 
                        for (int i = 0; i < la; i++) {
                            if (a[i] != b[i]) {
                                aLess = (a[i] < b[i]);
                                break; // первый отличающийся символ решает всё
                            }
                        }
                    }
                    if (aLess) {
                        minus = true;
                        for (int i = 0; i < n; i++) { // обмен A <-> B
                            int t = A[i];
                            A[i] = B[i];
                            B[i] = t;
                        }
                    }
                    int borrow = 0;
                    for (int i = 0; i < n; i++) {
                        int d = A[i] - B[i] - borrow;
                        if (d < 0) { d += 10; borrow = 1; } // заняли у старшего разряда
                        else        borrow = 0;
                        R[i] = d;
                    }
                }
                break;
            }
            case 3: {
                sign = '*';
                if (ok) {
                    for (int i = 0; i < la; i++)
                        for (int j = 0; j < lb; j++)
                            R[i + j] += A[i] * B[j];
                    // нормализация: в каждом разряде должно остаться 0..9,
                    // лишнее "переезжает" в старший разряд
                    for (int i = 0; i < n; i++) {
                        R[i + 1] += R[i] / 10;
                        R[i] = R[i] % 10;
                    }
                }
                break;
            }
            case 4: 
                escape = false;
                break;
            }
            if (position != 4) {
                if (!ok) {
                    cout << "Ошибка: в input.txt нужно 2 целых неотрицательных числа без ведущих нулей, до 50 цифр." << endl;
                }
                else {
                    int top = n - 1;
                    while (top > 0 && R[top] == 0) top--;
                    char res[250] = "";
                    int len = 0;
                    if (minus) res[len++] = '-'; // минус текстом
                    for (int i = top; i >= 0; i--)
                        res[len++] = char('0' + R[i]);
                    res[len] = 0;
                    int hx[250], hlen = 0; // hx — массив HEX-цифр (0..15)
                    int tmp[250];          // tmp — копия числа, которую будем "изнашивать"
                    int tlen = top + 1;
                    for (int i = 0; i < tlen; i++) tmp[i] = R[i];

                    bool zero = (tlen == 1 && tmp[0] == 0);
                    while (!zero) {
                        int carry = 0;
                        for (int i = tlen - 1; i >= 0; i--) { // деление столбиком на 16
                            int cur = carry * 10 + tmp[i];    // "снесли следующую цифру"
                            tmp[i] = cur / 16;               // целая часть идёт дальше
                            carry = cur % 16;               // остаток = HEX-цифра
                        }
                        while (tlen > 1 && tmp[tlen - 1] == 0) tlen--; // обрезали нули
                        hx[hlen++] = carry;
                        zero = (tlen == 1 && tmp[0] == 0); // число кончилось?
                    }
                    if (hlen == 0) hx[hlen++] = 0; // особый случай: результат — ноль
                    char hexstr[260] = "";
                    int slen = 0;
                    if (minus) hexstr[slen++] = '-';
                    for (int i = hlen - 1; i >= 0; i--)
                        hexstr[slen++] = (hx[i] < 10) ? char('0' + hx[i])
                        : char('A' + hx[i] - 10);
                    hexstr[slen] = 0;
                    int nbytes = hlen / 2;
                    unsigned char bytes[130] = { 0 };
                    for (int i = 0; i < nbytes; i++) {
                        unsigned char hi = (unsigned char)hx[hlen - 1 - 2 * i]; // старшая цифра пары
                        unsigned char lo = (unsigned char)hx[hlen - 2 - 2 * i]; // младшая цифра пары
                        bytes[i] = (unsigned char)((hi << 4) | lo); // hi в старшие биты, lo в младшие
                    }
                    if (minus) {
                        int borrow = 0;
                        for (int i = nbytes - 1; i >= 0; i--) {
                            int d = 0 - bytes[i] - borrow;
                            if (d < 0) { d += 256; borrow = 1; } // основание заёма — 256 (байт)
                            else borrow = 0;
                            bytes[i] = (unsigned char)d;
                        }
                    }
                    cout << a << " " << sign << " " << b << " = " << res << endl;

                    FILE* txt = nullptr;
                    if (fopen_s(&txt, "result.txt", "w") == 0 && txt) {
                        fprintf(txt, "%s\n", res);
                        fclose(txt); // без fclose данные могут не попасть на диск
                        cout << "Результат сохранён в result.txt" << endl;
                    }
                    else cout << "Не удалось создать result.txt" << endl;
                    FILE* bin = nullptr;
                    if (fopen_s(&bin, "result.bin", "wb") == 0 && bin) {
                        fwrite(bytes, 1, nbytes, bin); // nbytes байтов из массива bytes
                        fclose(bin);
                        cout << "Результат сохранён в result.bin" << endl;
                    }
                    else cout << "Не удалось создать result.bin" << endl;
                }
                // пауза, чтобы успеть прочитать результат, потом меню нарисуется заново
                cout << endl << "Нажмите любую клавишу, чтобы вернуться в меню...";
                _getch();
            }
        }
    }
    return 0; // 0 = программа завершилась успешно
}
