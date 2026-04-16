#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <memory>
using namespace std;

struct Option{
    string text;
    function<void()> action;
    Option(string t, function<void()> a) : text(t), action(a) {}
};

class Menu{
    private:
        vector<unique_ptr<Option>> options;
        string title;
        string color;
    public:

        Menu(string t, string c) : title(t), color(c){}
        
        int userInteraction(){
            size_t number = 0;
            do {
                showMenu();

                string line;
                getline(cin, line);

                // Parseo seguro
                try {
                    int parsed = stoi(line);
                    if (parsed < 1 || parsed > (int)options.size()) {
                        cout << "  Opcion fuera de rango. Presione Enter...";
                        cin.get();
                        continue;
                    }
                    number = static_cast<size_t>(parsed);
                } catch (...) {
                    cout << "  Entrada invalida. Presione Enter...";
                    cin.get();
                    continue;
                }

                options[number - 1]->action();

                if (number != options.size()){
                    cout << "\nPresione Enter para continuar...";
                    cin.get();
                }
            } while(number != options.size());
            return 0;
        }
        void showMenu(){
            system("clear");
            
            // Width of the menu
            size_t maxLen = title.size();
            for (size_t i = 0; i < options.size(); i++) {
                size_t lineLen = to_string(i+1).size() + 2 + options[i]->text.size();
                if (lineLen > maxLen) maxLen = lineLen;
            }
            
            size_t width = maxLen + 4; 
            string border(width, '=');
            
            cout << color;
            cout << "+" << border << "+" << endl;
            
            // Title in the middle
            size_t padding = (width - title.size()) / 2;
            cout << "|" << string(padding, ' ') << title 
                << string(width - padding - title.size(), ' ') << "|" << endl;
            
            cout << "+" << border << "+" << endl;
            
            // Main part: Options
            for (size_t i = 0; i < options.size(); i++) {
                string line = to_string(i+1) + ". " + options[i]->text;
                size_t spaces = width - line.size();
                cout << "| " << line << string(spaces - 1, ' ') << "|" << endl;
            }
            
            cout << "+" << border << "+" << endl;
            cout << "\033[0m"; // Color reset
            cout << "  Ingrese una opcion [1-" << options.size() << "]: ";
        }
        void addOption(string text, function<void()> action){
            // The pointer is created and moved to the vector.
            options.push_back(make_unique<Option>(text,action));
        }
};