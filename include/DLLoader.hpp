/*
** EPITECH PROJECT, 2025
** G-OOP-400-LIL-4-1-arcade-14
** File description:
** DLLoader.hpp
*/

#pragma once
#include <dlfcn.h>
#include <string>
#include <stdexcept>
#include <iostream>

template <typename T>
class DLLoader {
    private:
        void* handle;

    public:
        DLLoader(const std::string& filepath) {
            handle = dlopen(filepath.c_str(), RTLD_LAZY | RTLD_LOCAL |  RTLD_NODELETE);
            if (!handle) {
                throw std::runtime_error(dlerror());
            }
        }

        ~DLLoader() {
            if (handle) {
                dlclose(handle);
            }
        }

        T* getInstance(const std::string& symbolName) {
            void* sym = dlsym(handle, symbolName.c_str());
            if (!sym) {
                throw std::runtime_error(dlerror());
            }
            auto createFunc = reinterpret_cast<T* (*)()>(sym);
            return createFunc();
        }

        void destroyInstance(T* instance, const std::string& symbolName) {
            void* sym = dlsym(handle, symbolName.c_str());
            if (!sym) {
                throw std::runtime_error(dlerror());
            }
            auto destroyFunc = reinterpret_cast<void (*)(T*)>(sym);
            destroyFunc(instance);
        }
};