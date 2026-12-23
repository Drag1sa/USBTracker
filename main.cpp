#include <iostream>
#include <string>
#include <libudev.h>

// preberemo atribut naprave in shranimo kopijo vrednosti
std::string readAttribute(udev_device* device, const char* name) {
    const char* value = udev_device_get_sysattr_value(device, name);

    if (value == nullptr) {
        return {};
    }

    std::string text(value);

    // ce je vrednost prazna ali vsebuje samo presledke, vrnemo prazen niz
    if (text.find_first_not_of(" \t\r\n") == std::string::npos) {
        return {};
    }

    return text;
}

// za prikaz prazne vrednosti uporabimo besedo unknown
std::string displayValue(const std::string& value) {
    return value.empty() ? "Unknown" : value;
}

int main() {
    // ustvarimo kontekst, ki ga libudev potrebuje za delo z napravami
    udev* context = udev_new();

    if (context == nullptr) {
        std::cerr << "Failed to create udev context.\n";
        return 1;
    }

    // pripravimo objekt za iskanje naprav
    udev_enumerate* devices = udev_enumerate_new(context);

    if (devices == nullptr) {
        std::cerr << "Failed to create device enumerator.\n";
        udev_unref(context);
        return 1;
    }

    // izberemo usb naprave in izlocimo njihove posamezne vmesnike
    // izlocimo tudi korenska vozlisca, ker imajo devpath enak 0
    // nato zazenemo iskanje in ob prvi napaki sprostimo oba objekta
    if (udev_enumerate_add_match_subsystem(devices, "usb") < 0 ||
        udev_enumerate_add_match_property(devices, "DEVTYPE", "usb_device") < 0 ||
        udev_enumerate_add_nomatch_sysattr(devices, "devpath", "0") < 0 ||
        udev_enumerate_scan_devices(devices) < 0) {
        std::cerr << "Failed to enumerate USB devices.\n";
        udev_enumerate_unref(devices);
        udev_unref(context);
        return 1;
    }

    // vzamemo prvi zadetek in nastavimo stevec izpisanih naprav
    udev_list_entry* entry = udev_enumerate_get_list_entry(devices);
    int count = 0;

    while (entry != nullptr) {
        // iz zadetka dobimo pot v sysfs in ustvarimo objekt naprave
        const char* path = udev_list_entry_get_name(entry);
        udev_device* device = udev_device_new_from_syspath(context, path);

        if (device != nullptr) {
            const std::string manufacturer = readAttribute(device, "manufacturer");
            const std::string product = readAttribute(device, "product");
            const std::string vid = readAttribute(device, "idVendor");
            const std::string pid = readAttribute(device, "idProduct");
            const std::string serial = readAttribute(device, "serial");

            // nizi imajo svoje kopije, zato lahko sprostimo objekt naprave
            udev_device_unref(device);

            std::cout << "Manufacturer: " << displayValue(manufacturer) << '\n'
                      << "Product: " << displayValue(product) << '\n'
                      << "ID: " << displayValue(vid) << ':' << displayValue(pid) << '\n'
                      << "Serial: " << displayValue(serial) << "\n\n";

            ++count;
        } else {
            std::cerr << "Cannot read device: " << path << '\n';
        }

        entry = udev_list_entry_get_next(entry);
    }

    std::cout << "Total: " << count << '\n';

    // seznam pripada objektu za iskanje in se sprosti skupaj z njim
    udev_enumerate_unref(devices);
    udev_unref(context);
    return 0;
}