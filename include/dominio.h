#pragma once
#include <iostream>
#include <string>
#include "devices.h"
#include <algorithm>
#include <memory>
using namespace std;

class Dominio : public IComponent{
    private:
        string name;
        vector<shared_ptr<IComponent>> children;

    public:
        Dominio(const string& nameu) : name(nameu) {};
        void activate() override;
        void deactivate() override;
        string getName() override;
        void show(int indent) override;

        void add(shared_ptr<IComponent> comp);
        void remove(shared_ptr<IComponent> comp);
        void editState(const string& deviceName, int newValue, const string& newBrand, const string& newName, bool active);
        void activateAll();
        void deactivateAll();
        void activateSelected(const vector<string>& names);
        void deactivateSelected(const vector<string>& names);
        const vector<shared_ptr<IComponent>>& getBranch() const;
        ~Dominio() {};
};

