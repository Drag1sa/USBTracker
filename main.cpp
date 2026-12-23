#include <iostream>
#include <libudev.h>

int main() {
    udev* context = udev_new();

    if (context == nullptr) {
        std::cerr << "Failed to create udev context.\n";
        return 1;
    }

    udev_enumerate* devices = udev_enumerate_new(context);

    if (devices == nullptr) {
        std::cerr << "Failed to create udev enumerate.\n";
        udev_unref(context);
        return 1;
    }

    if (udev_enumerate_add_match_subsystem(devices, "usb") < 0 ||
        udev_enumerate_add_match_property(devices, "DEVTYPE", "usb_device") < 0 ||
        udev_enumerate_scan_devices(devices) < 0) {
        std::cerr << "Failed to enumerate USB devices.\n";
        udev_enumerate_unref(devices);
        udev_unref(context);
        return 1;
    }

    udev_list_entry* entry = udev_enumerate_get_list_entry(devices);

    while (entry != nullptr) {
        std::cout << udev_list_entry_get_name(entry) << "\n";
        entry = udev_list_entry_get_next(entry);
    }

    udev_enumerate_unref(devices);
    udev_unref(context);
    return 0;
}