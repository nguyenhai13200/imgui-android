#pragma once

//
// Created by GHr_Ryuuka on 05/12/2021.
//

#include "Includes.h"
#include "Logger.h"

namespace IL2Cpp {
	void Il2CppAttach(void *IL2Cpp_Handle = nullptr);
	
	void Il2CppGetStaticFieldValue(const char *image, const char *namespaze, const char *clazz, const char *name, void *output);
	void Il2CppGetStaticFieldValue(const char *namespaze, const char *clazz, const char *name, void *output);
	void Il2CppGetStaticFieldValue(const char *clazz, const char *name, void *output);

	void Il2CppSetStaticFieldValue(const char *image, const char *namespaze, const char *clazz, const char *name, void* value);
	
	void *Il2CppGetMethodOffset(const char *image, const char *namespaze, const char *clazz, const char *name, int argsCount, int index = 0);
	void *Il2CppGetMethodOffset(const char *namespaze, const char *clazz, const char *name, int argsCount);
	void *Il2CppGetMethodOffset(const char *clazz, const char *name, int argsCount);


    size_t Il2CppGetFieldOffset(const char *image, const char *namespaze, const char *clazz, const char *name);
    size_t Il2CppGetFieldOffset(const char *namespaze, const char *clazz, const char *name);
    size_t Il2CppGetFieldOffset(const char *clazz, const char *name);

    void* Il2CppNewObject(const char *image, const char *namespaze, const char *clazz);
    void* Il2CppNewObject(const char *namespaze, const char *clazz);

    void* Il2CppRuntimeInvokeBase(const char *image, const char *namespaze, const char *clazz, const char *name, int argCount, void* object, void** args);
    void Il2CppRuntimeActionInvoke(void* action);
    void CallListAdd(void* listInstance, void* newObject);

    template<typename... Args>
    void* Il2CppRuntimeInvoke(const char* image, const char* namespaze, const char* clazz, const char* name, void* object, Args&&... args) {
        constexpr int argCount = sizeof...(Args);
        auto argsTuple = std::make_tuple(std::forward<Args>(args)...);
        void* argPointers[argCount];
        auto fillArgPointers = [&]<std::size_t... I>(std::index_sequence<I...>) {
            ((argPointers[I] = (void*)(&std::get<I>(argsTuple))), ...);
        };
        fillArgPointers(std::make_index_sequence<argCount>{});
        return IL2Cpp::Il2CppRuntimeInvokeBase(image, namespaze, clazz, name, argCount, object, argPointers);
    }
}




template<typename T> struct Il2CppArray {
    void *klass;
    void *monitor;
    void *bounds;
    int max_length;
    T m_Items[65535];

    int getLength() {
        return max_length;
    }

    T *getPointer() {
        return (T *)m_Items;
    }

    T &operator[](int i) {
        return m_Items[i];
    }

    T &operator[](int i) const {
        return m_Items[i];
    }
};

template<typename T>
using Array = Il2CppArray<T>;

struct Il2CppString {
    void *klass;
    void *monitor;
    int32_t length;
    uint16_t start_char;

    std::string CString();

    const wchar_t *WCString();

    static Il2CppString *Create(const char *s);
    static Il2CppString *Create(const wchar_t *s, int len);

    int getLength() {
        return length;
    }
};

typedef Il2CppString String;

template<typename T> struct Il2CppList {
    void *klass;
    void *unk1;
    Il2CppArray<T> *items;
    int size;
    int version;

    T *getItems() {
        return items->getPointer();
    }

    int getSize() {
        return size;
    }

    int getVersion() {
        return version;
    }

    T &operator[](int i) {
        return items->m_Items[i];
    }

    T &operator[](int i) const {
        return items->m_Items[i];
    }
};

template<typename T>
using List = Il2CppList<T>;

template<typename K, typename V> struct Il2CppDictionary {
    void *klass;
    void *unk1;
    Il2CppArray<int **> *table;
    Il2CppArray<void **> *linkSlots;
    Il2CppArray<K> *keys;
    Il2CppArray<V> *values;
    int touchedSlots;
    int emptySlot;
    int size;

    K *getKeys() {
        return keys->getPointer();
    }

    V *getValues() {
        return values->getPointer();
    }

    int getNumKeys() {
        return keys->getLength();
    }

    int getNumValues() {
        return values->getLength();
    }

    int getSize() {
        return size;
    }
};

template<typename K, typename V>
using Dictionary = Il2CppDictionary<K, V>;
