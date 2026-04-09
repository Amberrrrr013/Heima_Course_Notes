#include <iostream>
#include <string>
#include <vector>
using namespace std;

/*
 * ==========================================
 * Computer Assembly Demo (Polymorphism)
 * ==========================================
 *
 * Components: Motherboard, CPU, GPU, Memory, Storage, PowerSupply
 * Each component has abstract base class
 * Different vendors implement their own versions
 */

// ==================== Component Base Classes ====================

class Component {
public:
    Component(const string& name, const string& vendor)
        : name(name), vendor(vendor) {}
    virtual ~Component() {}

    virtual void work() = 0;
    string getName() const { return name; }
    string getVendor() const { return vendor; }

protected:
    string name;
    string vendor;
};


class CPU : public Component {
public:
    CPU(const string& vendor, const string& model)
        : Component("CPU", vendor), model(model) {}

    void work() override {
        cout << "  [CPU] " << vendor << " " << model << " is processing..." << endl;
    }

    string getModel() const { return model; }

private:
    string model;
};


class GPU : public Component {
public:
    GPU(const string& vendor, const string& model)
        : Component("GPU", vendor), model(model) {}

    void work() override {
        cout << "  [GPU] " << vendor << " " << model << " is rendering graphics..." << endl;
    }

    string getModel() const { return model; }

private:
    string model;
};


class Motherboard : public Component {
public:
    Motherboard(const string& vendor, const string& model)
        : Component("Motherboard", vendor), model(model) {}

    void work() override {
        cout << "  [Motherboard] " << vendor << " " << model << " is connecting all components..." << endl;
    }

    string getModel() const { return model; }

private:
    string model;
};


class Memory : public Component {
public:
    Memory(const string& vendor, int sizeGB)
        : Component("Memory", vendor), sizeGB(sizeGB) {}

    void work() override {
        cout << "  [Memory] " << vendor << " " << sizeGB << "GB is loading data..." << endl;
    }

    int getSize() const { return sizeGB; }

private:
    int sizeGB;
};


class Storage : public Component {
public:
    Storage(const string& vendor, const string& type, int sizeGB)
        : Component("Storage", vendor), type(type), sizeGB(sizeGB) {}

    void work() override {
        cout << "  [Storage] " << vendor << " " << type << " " << sizeGB << "GB is reading/writing..." << endl;
    }

    string getType() const { return type; }
    int getSize() const { return sizeGB; }

private:
    string type;
    int sizeGB;
};


class PowerSupply : public Component {
public:
    PowerSupply(const string& vendor, int wattage)
        : Component("PowerSupply", vendor), wattage(wattage) {}

    void work() override {
        cout << "  [PowerSupply] " << vendor << " " << wattage << "W is supplying power..." << endl;
    }

    int getWattage() const { return wattage; }

private:
    int wattage;
};


// ==================== Computer Class ====================

class Computer {
public:
    Computer(const string& name) : name(name) {}

    void installCPU(CPU* cpu) { this->cpu = cpu; }
    void installGPU(GPU* gpu) { this->gpu = gpu; }
    void installMotherboard(Motherboard* mb) { this->motherboard = mb; }
    void installMemory(Memory* mem) { this->memory = mem; }
    void installStorage(Storage* storage) { this->storage = storage; }
    void installPowerSupply(PowerSupply* ps) { this->powerSupply = ps; }

    void showSpecs() {
        cout << "\n=== " << name << " Specifications ===" << endl;
        if (cpu) cout << "CPU: " << cpu->getVendor() << " " << cpu->getModel() << endl;
        if (gpu) cout << "GPU: " << gpu->getVendor() << " " << gpu->getModel() << endl;
        if (motherboard) cout << "Motherboard: " << motherboard->getVendor() << " " << motherboard->getModel() << endl;
        if (memory) cout << "Memory: " << memory->getVendor() << " " << memory->getSize() << "GB" << endl;
        if (storage) cout << "Storage: " << storage->getVendor() << " " << storage->getType() << " " << storage->getSize() << "GB" << endl;
        if (powerSupply) cout << "PowerSupply: " << powerSupply->getVendor() << " " << powerSupply->getWattage() << "W" << endl;
    }

    void run() {
        cout << "\n>>> Starting " << name << "..." << endl;

        if (powerSupply) powerSupply->work();
        if (motherboard) motherboard->work();
        if (cpu) cpu->work();
        if (memory) memory->work();
        if (storage) storage->work();
        if (gpu) gpu->work();

        cout << ">>> " << name << " is running successfully!" << endl;
    }

    ~Computer() {
        delete cpu;
        delete gpu;
        delete motherboard;
        delete memory;
        delete storage;
        delete powerSupply;
    }

private:
    string name;
    CPU* cpu = nullptr;
    GPU* gpu = nullptr;
    Motherboard* motherboard = nullptr;
    Memory* memory = nullptr;
    Storage* storage = nullptr;
    PowerSupply* powerSupply = nullptr;
};


// ==================== Main: Build 3 Different Computers ====================

int main() {
    cout << "========== Computer Assembly Demo ==========" << endl;

    // ==================== Computer 1: Gaming PC ====================
    cout << "\n" << string(50, '=') << endl;
    Computer gamingPC("Gaming PC");

    gamingPC.installCPU(new CPU("Intel", "Core i9-14900K"));
    gamingPC.installGPU(new GPU("NVIDIA", "RTX 4090"));
    gamingPC.installMotherboard(new Motherboard("ASUS", "ROG Maximus Z790"));
    gamingPC.installMemory(new Memory("Corsair", 64));
    gamingPC.installStorage(new Storage("Samsung", "NVMe SSD", 2000));
    gamingPC.installPowerSupply(new PowerSupply("Corsair", 1200));

    gamingPC.showSpecs();
    gamingPC.run();


    // ==================== Computer 2: Workstation ====================
    cout << "\n" << string(50, '=') << endl;
    Computer workstation("AMD Workstation");

    workstation.installCPU(new CPU("AMD", "Ryzen Threadripper 7980X"));
    workstation.installGPU(new GPU("AMD", "Radeon PRO W7900"));
    workstation.installMotherboard(new Motherboard("Gigabyte", "TRX50 AERO"));
    workstation.installMemory(new Memory(" Kingston", 128));
    workstation.installStorage(new Storage("WD", "NVMe SSD", 4000));
    workstation.installPowerSupply(new PowerSupply("Seasonic", 1600));

    workstation.showSpecs();
    workstation.run();


    // ==================== Computer 3: Office PC ====================
    cout << "\n" << string(50, '=') << endl;
    Computer officePC("Office PC");

    officePC.installCPU(new CPU("AMD", "Ryzen 5 7600"));
    officePC.installGPU(new GPU("ASUS", "GeForce RTX 4060"));
    officePC.installMotherboard(new Motherboard("MSI", "PRO B650-P"));
    officePC.installMemory(new Memory("Crucial", 32));
    officePC.installStorage(new Storage("Samsung", "SATA SSD", 512));
    officePC.installPowerSupply(new PowerSupply("be quiet!", 650));

    officePC.showSpecs();
    officePC.run();


    cout << "\n" << string(50, '=') << endl;
    cout << "\n========== Summary ==========" << endl;
    cout << "Polymorphism: Different vendors implement same Component interface" << endl;
    cout << "Encapsulation: Each component hides internal details" << endl;
    cout << "Extensibility: Add new vendors without modifying existing code" << endl;
    cout << "Computer class delegates work() to each component polymorphically" << endl;

    return 0;
}
