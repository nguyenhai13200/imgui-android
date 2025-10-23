

#include "Il2cpp.h"
#include "Logger.h"
#include <unordered_map>
#include <string>
#include <tuple>

typedef unsigned short UTF16;
typedef wchar_t UTF32;
typedef char UTF8;

typedef struct Il2CppClass Il2CppClass;
typedef struct Il2CppType Il2CppType;
typedef struct EventInfo EventInfo;
typedef struct MethodInfo MethodInfo;
typedef struct FieldInfo FieldInfo;
typedef struct PropertyInfo PropertyInfo;

typedef struct Il2CppAssembly Il2CppAssembly;
typedef struct Il2CppDelegate Il2CppDelegate;
typedef struct Il2CppDomain Il2CppDomain;
typedef struct Il2CppImage Il2CppImage;
typedef struct Il2CppException Il2CppException;
typedef struct Il2CppProfiler Il2CppProfiler;
typedef struct Il2CppObject Il2CppObject;
typedef struct Il2CppReflectionMethod Il2CppReflectionMethod;
typedef struct Il2CppReflectionType Il2CppReflectionType;
typedef struct Il2CppString Il2CppString;
typedef struct Il2CppThread Il2CppThread;
typedef struct Il2CppAsyncResult Il2CppAsyncResult;
typedef struct Il2CppManagedMemorySnapshot Il2CppManagedMemorySnapshot;
typedef struct Il2CppCustomAttrInfo Il2CppCustomAttrInfo;

typedef void (*Il2CppMethodPointer)();
typedef void* (*InvokerMethod)(Il2CppMethodPointer, const MethodInfo*, void*, void**);

typedef struct Il2CppArrayType
{
    const Il2CppType* etype;
    uint8_t rank;
    uint8_t numsizes;
    uint8_t numlobounds;
    int *sizes;
    int *lobounds;
} Il2CppArrayType;
typedef struct Il2CppGenericInst
{
    uint32_t type_argc;
    const Il2CppType **type_argv;
} Il2CppGenericInst;


typedef struct Il2CppGenericContext
{
    /* The instantiation corresponding to the class generic parameters */
    const Il2CppGenericInst *class_inst;
    /* The instantiation corresponding to the method generic parameters */
    const Il2CppGenericInst *method_inst;
} Il2CppGenericContext;

typedef struct Il2CppGenericParameter
{
    int ownerIndex;  /* Type or method this parameter was defined in. */
    int nameIndex;
    int constraintsStart;
    int16_t constraintsCount;
    uint16_t num;
    uint16_t flags;
} Il2CppGenericParameter;

typedef struct Il2CppGenericContainer
{
    /* index of the generic type definition or the generic method definition corresponding to this container */
    int32_t ownerIndex; // either index into Il2CppClass metadata array or Il2CppMethodDefinition array
    int32_t type_argc;
    /* If true, we're a generic method, otherwise a generic type definition. */
    int32_t is_method;
    /* Our type parameters. */
    int genericParameterStart;
} Il2CppGenericContainer;

typedef struct Il2CppGenericClass
{
    int typeDefinitionIndex;    /* the generic type definition */
    Il2CppGenericContext context;   /* a context that contains the type instantiation doesn't contain any method instantiation */
    Il2CppClass *cached_class;  /* if present, the Il2CppClass corresponding to the instantiation.  */
} Il2CppGenericClass;

typedef enum Il2CppTypeEnum
{
    IL2CPP_TYPE_END        = 0x00,       /* End of List */
    IL2CPP_TYPE_VOID       = 0x01,
    IL2CPP_TYPE_BOOLEAN    = 0x02,
    IL2CPP_TYPE_CHAR       = 0x03,
    IL2CPP_TYPE_I1         = 0x04,
    IL2CPP_TYPE_U1         = 0x05,
    IL2CPP_TYPE_I2         = 0x06,
    IL2CPP_TYPE_U2         = 0x07,
    IL2CPP_TYPE_I4         = 0x08,
    IL2CPP_TYPE_U4         = 0x09,
    IL2CPP_TYPE_I8         = 0x0a,
    IL2CPP_TYPE_U8         = 0x0b,
    IL2CPP_TYPE_R4         = 0x0c,
    IL2CPP_TYPE_R8         = 0x0d,
    IL2CPP_TYPE_STRING     = 0x0e,
    IL2CPP_TYPE_PTR        = 0x0f,       /* arg: <type> token */
    IL2CPP_TYPE_BYREF      = 0x10,       /* arg: <type> token */
    IL2CPP_TYPE_VALUETYPE  = 0x11,       /* arg: <type> token */
    IL2CPP_TYPE_CLASS      = 0x12,       /* arg: <type> token */
    IL2CPP_TYPE_VAR        = 0x13,       /* Generic parameter in a generic type definition, represented as number (compressed unsigned integer) number */
    IL2CPP_TYPE_ARRAY      = 0x14,       /* type, rank, boundsCount, bound1, loCount, lo1 */
    IL2CPP_TYPE_GENERICINST = 0x15,     /* <type> <type-arg-count> <type-1> \x{2026} <type-n> */
    IL2CPP_TYPE_TYPEDBYREF = 0x16,
    IL2CPP_TYPE_I          = 0x18,
    IL2CPP_TYPE_U          = 0x19,
    IL2CPP_TYPE_FNPTR      = 0x1b,        /* arg: full method signature */
    IL2CPP_TYPE_OBJECT     = 0x1c,
    IL2CPP_TYPE_SZARRAY    = 0x1d,       /* 0-based one-dim-array */
    IL2CPP_TYPE_MVAR       = 0x1e,       /* Generic parameter in a generic method definition, represented as number (compressed unsigned integer)  */
    IL2CPP_TYPE_CMOD_REQD  = 0x1f,       /* arg: typedef or typeref token */
    IL2CPP_TYPE_CMOD_OPT   = 0x20,       /* optional arg: typedef or typref token */
    IL2CPP_TYPE_INTERNAL   = 0x21,       /* CLR internal type */

    IL2CPP_TYPE_MODIFIER   = 0x40,       /* Or with the following types */
    IL2CPP_TYPE_SENTINEL   = 0x41,       /* Sentinel for varargs method signature */
    IL2CPP_TYPE_PINNED     = 0x45,       /* Local var that points to pinned object */

    IL2CPP_TYPE_ENUM       = 0x55        /* an enumeration */
} Il2CppTypeEnum;

typedef struct Il2CppType
{
    union
    {
        // We have this dummy field first because pre C99 compilers (MSVC) can only initializer the first value in a union.
        void* dummy;
        int klassIndex; /* for VALUETYPE and CLASS */
        const Il2CppType *type;   /* for PTR and SZARRAY */
        Il2CppArrayType *array; /* for ARRAY */
        int genericParameterIndex; /* for VAR and MVAR */
        Il2CppGenericClass *generic_class; /* for GENERICINST */
    } data;
    unsigned int attrs    : 16; /* param attributes or field flags */
    Il2CppTypeEnum type     : 8;
    unsigned int num_mods : 6;  /* max 64 modifiers follow at the end */
    unsigned int byref    : 1;
    unsigned int pinned   : 1;  /* valid when included in a local var signature */
    //MonoCustomMod modifiers [MONO_ZERO_LEN_ARRAY]; /* this may grow */
} Il2CppType;

struct VirtualInvokeData {
    Il2CppMethodPointer methodPtr;
    const MethodInfo* method;
};

typedef struct Il2CppClass
{
    const void* image;
    void* gc_desc;
    const char* name;
    const char* namespaze;
    int byval_arg;
    int this_arg;
    Il2CppClass* element_class;
    Il2CppClass* castClass;
    Il2CppClass* declaringType;
    Il2CppClass* parent;
    void *generic_class;
    const void* typeDefinition; // non-NULL for Il2CppClass's constructed from type defintions
    const void* interopData;
    Il2CppClass* klass; // hack to pretend we are a MonoVTable. Points to ourself
    // End always valid fields

    // The following fields need initialized before access. This can be done per field or as an aggregate via a call to Class::Init
    void* fields; // Initialized in SetupFields
    const void* events; // Initialized in SetupEvents
    const void* properties; // Initialized in SetupProperties
    const void** methods; // Initialized in SetupMethods
    void** nestedTypes; // Initialized in SetupNestedTypes
    void** implementedInterfaces; // Initialized in SetupInterfaces
    void* interfaceOffsets; // Initialized in Init
    void* static_fields; // Initialized in Init
    const void* rgctx_data; // Initialized in Init
    // used for fast parent checks
    Il2CppClass** typeHierarchy; // Initialized in SetupTypeHierachy
    // End initialization required fields

    uint32_t initializationExceptionGCHandle;

    uint32_t cctor_started;
    uint32_t cctor_finished;
//    ALIGN_TYPE(8) uint64_t cctor_thread;

    // Remaining fields are always valid except where noted
    int genericContainerIndex;
    uint32_t instance_size;
    uint32_t actualSize;
    uint32_t element_size;
    int32_t native_size;
    uint32_t static_fields_size;
    uint32_t thread_static_fields_size;
    int32_t thread_static_fields_offset;
    uint32_t flags;
    uint32_t token;

    uint16_t method_count; // lazily calculated for arrays, i.e. when rank > 0
    uint16_t property_count;
    uint16_t field_count;
    uint16_t event_count;
    uint16_t nested_type_count;
    uint16_t vtable_count; // lazily calculated for arrays, i.e. when rank > 0
    uint16_t interfaces_count;
    uint16_t interface_offsets_count; // lazily calculated for arrays, i.e. when rank > 0
    VirtualInvokeData vtable[255];
    uint8_t typeHierarchyDepth; // Initialized in SetupTypeHierachy
    uint8_t genericRecursionDepth;
    uint8_t rank;
    uint8_t minimumAlignment; // Alignment of this type
    uint8_t naturalAligment; // Alignment of this type without accounting for packing
    uint8_t packingSize;

    // this is critical for performance of Class::InitFromCodegen. Equals to initialized && !has_initialization_error at all times.
    // Use Class::UpdateInitializedAndNoError to update
    uint8_t initialized_and_no_error : 1;

    uint8_t valuetype : 1;
    uint8_t initialized : 1;
    uint8_t enumtype : 1;
    uint8_t is_generic : 1;
    uint8_t has_references : 1;
    uint8_t init_pending : 1;
    uint8_t size_inited : 1;
    uint8_t has_finalize : 1;
    uint8_t has_cctor : 1;
    uint8_t is_blittable : 1;
    uint8_t is_import_or_windows_runtime : 1;
    uint8_t is_vtable_initialized : 1;
    uint8_t has_initialization_error : 1;
} Il2CppClass;
typedef struct Il2CppGenericMethod
{
    const MethodInfo* methodDefinition;
    Il2CppGenericContext context;
} Il2CppGenericMethod;

typedef struct Il2CppMethodDefinition
{
    int nameIndex;
    int declaringType;
    int returnType;
    int parameterStart;
    int genericContainerIndex;
    int methodIndex;
    int invokerIndex;
    int reversePInvokeWrapperIndex;
    int rgctxStartIndex;
    int32_t rgctxCount;
    uint32_t token;
    uint16_t flags;
    uint16_t iflags;
    uint16_t slot;
    uint16_t parameterCount;
} Il2CppMethodDefinition;

typedef union Il2CppRGCTXData
{
    void* rgctxDataDummy;
    const MethodInfo* method;
    const Il2CppType* type;
    Il2CppClass* klass;
} Il2CppRGCTXData;

typedef struct ParameterInfo
{
    const char* name;
    int32_t position;
    uint32_t token;
    const Il2CppType* parameter_type;
} ParameterInfo;

typedef struct MethodInfo
{
    void* methodPointer;
    InvokerMethod invoker_method;
    const char* name;
    Il2CppClass *klass;
    const Il2CppType *return_type;
    const ParameterInfo* parameters;

    union
    {
        const Il2CppRGCTXData* rgctx_data; /* is_inflated is true and is_generic is false, i.e. a generic instance method */
        const Il2CppMethodDefinition* methodDefinition;
    };

    /* note, when is_generic == true and is_inflated == true the method represents an uninflated generic method on an inflated type. */
    union
    {
        const Il2CppGenericMethod* genericMethod; /* is_inflated is true */
        const Il2CppGenericContainer* genericContainer; /* is_inflated is false and is_generic is true */
    };

    uint32_t token;
    uint16_t flags;
    uint16_t iflags;
    uint16_t slot;
    uint8_t parameters_count;
    uint8_t is_generic : 1; /* true if method is a generic method definition */
    uint8_t is_inflated : 1; /* true if declaring_type is a generic instance or if method is a generic instance*/
    uint8_t wrapper_type : 1; /* always zero (MONO_WRAPPER_NONE) needed for the debugger */
    uint8_t is_marshaled_from_native : 1; /* a fake MethodInfo wrapping a native function pointer */
} MethodInfo;



namespace {
	Il2CppString *(*il2cpp_string_new)(const char *str);
    Il2CppString *(*il2cpp_string_new_utf16)(const wchar_t *str, int32_t length);
	void **(*il2cpp_domain_get_assemblies)(const void *domain, size_t *size);
	void *(*il2cpp_domain_get)();
    void *(*il2cpp_object_new)(void* klass);
    void (*il2cpp_runtime_object_init)(void *obj);
    void* (*il2cpp_runtime_invoke)(MethodInfo* method, void *obj, void **params, void *exc);
	const void *(*il2cpp_assembly_get_image)(const void *assembly);
	const char *(*il2cpp_image_get_name)(const void *image);
    Il2CppClass *(*il2cpp_class_from_name)(const void *image, const char *namespaze, const char *name);
    Il2CppClass *(*il2cpp_class_get_field_from_name)(Il2CppClass* klass, const char *name);
    Il2CppType *(*il2cpp_class_get_type)(Il2CppClass *klass);
	void (*il2cpp_field_static_get_value)(void *field, void *value);
    void (*il2cpp_field_static_set_value)(void *field, void *value);
    MethodInfo *(*il2cpp_class_get_method_from_name)(Il2CppClass* klass, const char *name, int argsCount);
    MethodInfo *(*il2cpp_class_get_methods)(Il2CppClass* klass, void* *iter);
    void* (*il2cpp_class_get_fields)(Il2CppClass* klass, void* *iter);
    const char *(*il2cpp_method_get_name)(MethodInfo* method);
	size_t (*il2cpp_method_get_param_count)(MethodInfo* method);
    const Il2CppType* (*il2cpp_method_get_param)(const MethodInfo * method, int index);
	size_t (*il2cpp_field_get_offset)(void *field);
    bool (*il2cpp_is_vm_thread)(void * thread);
    size_t (*il2cpp_image_get_class_count)(const void *image);
    Il2CppClass *(*il2cpp_image_get_class)(void *image, size_t index);
    const char *(*il2cpp_class_get_name)(Il2CppClass* klass);
    const char *(*il2cpp_class_get_namespace)(Il2CppClass* klass);
    Il2CppClass *(*il2cpp_class_from_type)(const Il2CppType* type);
    Il2CppClass *(*il2cpp_object_get_class)(const Il2CppObject* obj);
    const Il2CppType* (*il2cpp_field_get_type)(void *field);
    const Il2CppType* (*il2cpp_method_get_return_type)(MethodInfo* method);
}

void *Il2CppGetImageByName(const char *image) {
	size_t size;
	
	void **assemblies = il2cpp_domain_get_assemblies(il2cpp_domain_get(), &size);
	
	for(int i = 0; i < size; ++i) {
		void *img = (void *)il2cpp_assembly_get_image(assemblies[i]);
		const char *img_name = il2cpp_image_get_name(img);
		
		if (strcmp(img_name, image) == 0) {
			return img;
		}
	}
	return nullptr;
}

std::string FullName(const Il2CppType* type) {
    if (!type) return "";
    if (type->type == IL2CPP_TYPE_GENERICINST) {
        const Il2CppGenericClass* genericClass = type->data.generic_class;
        if (!genericClass) return "";
        const char* baseClassName = il2cpp_class_get_name(genericClass->cached_class);
        std::string fullName = baseClassName;
        size_t pos = fullName.find('`');
        if (pos != std::string::npos) fullName = fullName.substr(0, pos);
        const Il2CppGenericInst* genericInst = genericClass->context.class_inst;
        if (genericInst && genericInst->type_argc > 0) {
            fullName += "<";
            for (uint32_t gi = 0; gi < genericInst->type_argc; ++gi) {
                if (gi > 0) fullName += ", ";
                Il2CppClass *param_klass = il2cpp_class_from_type(genericInst->type_argv[gi]);
                fullName += std::string(il2cpp_class_get_name(param_klass));
            }
            fullName += ">";
        }
        return fullName;
    }
    return "";
}

Il2CppClass *Il2CppGetClassType(const char *image, const char *namespaze, const char *clazz) {
	static std::map<std::string, Il2CppClass *> cache;
	
	std::string s = image;
	s += namespaze;
	s += clazz;
	if (cache.count(s) > 0)
		return cache[s];
		
	void *img = Il2CppGetImageByName(image);
	if (!img) {
		return nullptr;
	}


	Il2CppClass* klass = il2cpp_class_from_name(img, namespaze, clazz);
	if (!klass) {
        int classCount = il2cpp_image_get_class_count(img);
        for (int i = 0; i < classCount; ++i) {
            auto klass = il2cpp_image_get_class(img, i);
            if (!klass) {
                continue;
            }
            // 1. Quét fields
            void *field_iter = nullptr;
            while (auto field = il2cpp_class_get_fields(klass, &field_iter)) {
                auto field_type = il2cpp_field_get_type(field);
                auto field_class = il2cpp_class_from_type(field_type);
                const Il2CppType* type = il2cpp_class_get_type(field_class);
                if (FullName(type) == clazz) {
//                    LOGI("Found in field_class: %s", il2cpp_class_get_name(field_class));
                    cache[s] = field_class;
                    return field_class;
                }
            }
            void *method_iter = nullptr;
            while (auto method = il2cpp_class_get_methods(klass, &method_iter)) {
                auto type = il2cpp_method_get_return_type(method);
                auto klass = il2cpp_class_from_type(type);
                if (FullName(type) == clazz) {
//                    LOGI("Found in method_class: %s", il2cpp_class_get_name(klass));
                    cache[s] = klass;
                    return klass;
                }

                auto param_count = il2cpp_method_get_param_count(method);
                for (int i = 0; i < param_count; ++i) {
                    auto param_type = il2cpp_method_get_param(method, i);
                    auto klass2 = il2cpp_class_from_type(param_type);
                    if (FullName(param_type) == clazz) {
//                        LOGI("FullName: %s", FullName(param_type).c_str());
//                        LOGI("methodName: %s", il2cpp_method_get_name(method));
//                        LOGI("klass Found in param_class: %s", il2cpp_class_get_name(klass));
//                        LOGI("klass2 Found in param_class: %s", il2cpp_class_get_name(klass2));
                        cache[s] = klass2;
                        return klass2;
                    }
                }
            }

        }
		return nullptr;
	}
	
	cache[s] = klass;
	return klass;
}

void IL2Cpp::Il2CppGetStaticFieldValue(const char *image, const char *namespaze, const char *clazz, const char *name, void *output) {
	Il2CppClass* klass = Il2CppGetClassType(image, namespaze, clazz);
	if (!klass) {
		return;
	}
    void *field = il2cpp_class_get_field_from_name(klass, name);
	if (!field) {
		return;
	}
	il2cpp_field_static_get_value(field, output);
}

void IL2Cpp::Il2CppGetStaticFieldValue(const char *namespaze, const char *clazz, const char *name, void *output) {
    static std::unordered_map<std::string, Il2CppClass*> cache;
    std::string key = std::string(namespaze) + "|" + clazz + "|" + name;
    auto it = cache.find(key);
    if (it != cache.end()) {
        void *field = il2cpp_class_get_field_from_name(it->second, name);
        if (!field) {
            return;
        }
        il2cpp_field_static_get_value(field, output);
        return;
    }
    size_t size;
    void **assemblies = il2cpp_domain_get_assemblies(il2cpp_domain_get(), &size);
    for(int i = 0; i < size; ++i) {
        void *img = (void *)il2cpp_assembly_get_image(assemblies[i]);
        const char *img_name = il2cpp_image_get_name(img);
        Il2CppClass* klass = Il2CppGetClassType(img_name, namespaze, clazz);
        if (klass) {
            void *field = il2cpp_class_get_field_from_name(klass, name);
            if (!field) {
                return;
            }
            il2cpp_field_static_get_value(field, output);
            cache[key] = klass;
        }
    }
}


void IL2Cpp::Il2CppGetStaticFieldValue(const char *clazz, const char *name, void *output) {
    static std::unordered_map<std::string, Il2CppClass*> cache;
    std::string key = std::string(clazz) + "|" + name;
    auto it = cache.find(key);
    if (it != cache.end()) {
        void *field = il2cpp_class_get_field_from_name(it->second, name);
        if (!field) {
            return;
        }
        il2cpp_field_static_get_value(field, output);
        return;
    }
    size_t size;
    void **assemblies = il2cpp_domain_get_assemblies(il2cpp_domain_get(), &size);
    for(int i = 0; i < size; ++i) {
        void *image = (void *)il2cpp_assembly_get_image(assemblies[i]);
        auto classCount = il2cpp_image_get_class_count(image);
        for (int j = 0; j < classCount; ++j) {
            Il2CppClass* klass = il2cpp_image_get_class(image, j);
            if (!klass) {
                continue;
            }
            const char *nameClazz = il2cpp_class_get_name(klass);
            if (strcmp(nameClazz, clazz) == 0) {
                void *field = il2cpp_class_get_field_from_name(klass, name);
                if (!field) {
                    return;
                }
                il2cpp_field_static_get_value(field, output);
                cache[key] = klass;
            }

        }
    }
}


void IL2Cpp::Il2CppSetStaticFieldValue(const char *image, const char *namespaze, const char *clazz, const char *name, void* value) {
	Il2CppClass* klass = Il2CppGetClassType(image, namespaze, clazz);
	if (!klass) {
		return;
	}
	void *field = il2cpp_class_get_field_from_name(klass, name);
	if (!field) {
		return;
	}
	il2cpp_field_static_set_value(field, value);
}

void *IL2Cpp::Il2CppGetMethodOffset(const char *image, const char *namespaze, const char *clazz, const char *name, int argsCount, int index) {
//    LOGI("image: %s, namespaze: %s, clazz: %s, name: %s, argsCount: %d, index: %d", image, namespaze, clazz, name, argsCount, index);
    static std::unordered_map<std::string, void*> cache;
    std::string key = std::string(image) + "|" + namespaze + "|" + clazz + "|" + name + "|" + std::to_string(argsCount) + "|" + std::to_string(index);
    auto it = cache.find(key);
    if (it != cache.end()) {
        return it->second;
    }
    uintptr_t il2cpp_base = 0;
    if (il2cpp_domain_get_assemblies) {
        Dl_info dlInfo;
        if (dladdr((void *) il2cpp_domain_get_assemblies, &dlInfo)) {
            il2cpp_base = reinterpret_cast<uint64_t>(dlInfo.dli_fbase);
        }
    }
    if (index > 0){
        size_t size;
        void **assemblies = il2cpp_domain_get_assemblies(il2cpp_domain_get(), &size);
        int cahceIndex = 0;
        for(int i = 0; i < size; ++i) {
            void *image = (void *)il2cpp_assembly_get_image(assemblies[i]);
            auto classCount = il2cpp_image_get_class_count(image);
            for (int j = 0; j < classCount; ++j) {
                Il2CppClass* klass = il2cpp_image_get_class(image, j);
                if (!klass) {
                    continue;
                }
                const char *nameClazz = il2cpp_class_get_name(klass);
                if (strcmp(nameClazz, clazz) == 0) {
                    void *iter = nullptr;
                    while (auto method = (MethodInfo*) il2cpp_class_get_methods(klass, &iter)) {
                        const char* className = il2cpp_class_get_name(klass);
                        const char* methodName = il2cpp_method_get_name(method);
                        int paramCount = il2cpp_method_get_param_count(method);
                        if (strcmp(className, clazz) == 0 && strcmp(methodName, name) == 0 && paramCount == argsCount) {
                            cahceIndex++;
                            LOGI("%s %s %d", className, methodName, il2cpp_method_get_param_count(method));
                            if (cahceIndex != index) {
                                continue;
                            }
                            uintptr_t methodAddress = (uintptr_t) method->methodPointer - il2cpp_base;
                            LOGI("%s %s %d %lx", className, methodName, paramCount, methodAddress);
                            cache[key] = method->methodPointer;
                            return method->methodPointer;
                        }
                    }
                }
            }
        }
        LOGE("Il2CppGetMethodOffset not found %s %s %s %s %d %d", image, namespaze, clazz, name, argsCount, index);
        return nullptr;
    }
    Il2CppClass* klass = Il2CppGetClassType(image, namespaze, clazz);
	if (!klass) {
        LOGE("Il2CppGetMethodOffset not found class %s %s %s", image, namespaze, clazz);
		return nullptr;
	}
	void **method = (void**)il2cpp_class_get_method_from_name(klass, name, argsCount);
	if (!method) {
        LOGE("Il2CppGetMethodOffset not found %s %s %s %s %d", image, namespaze, clazz, name, argsCount);
		return nullptr;
	}
    cache[key] = *method;
	return *method;
}
void *IL2Cpp::Il2CppGetMethodOffset(const char *namespaze, const char *clazz, const char *name, int argsCount) {
//    LOGI("Il2CppGetMethodOffset %s %s %s %d", namespaze, clazz, name, argsCount);
    static std::unordered_map<std::string, void*> cache;
    std::string key = std::string(namespaze) + "|" + clazz + "|" + name + "|" + std::to_string(argsCount);
    auto it = cache.find(key);
    if (it != cache.end()) {
        return it->second;
    }
    size_t size;
    void **assemblies = il2cpp_domain_get_assemblies(il2cpp_domain_get(), &size);
    for(int i = 0; i < size; ++i) {
        void *img = (void *)il2cpp_assembly_get_image(assemblies[i]);
        const char *img_name = il2cpp_image_get_name(img);
        Il2CppClass* klass = Il2CppGetClassType(img_name, namespaze, clazz);
        if (klass) {
            void **method = (void**)il2cpp_class_get_method_from_name(klass, name, argsCount);
            if (method) {
                cache[key] = *method;
                return *method;
            }
        }
    }
    LOGE("Il2CppGetMethodOffset not found %s %s %s %d", namespaze, clazz, name, argsCount);
    return nullptr;
}
void *IL2Cpp::Il2CppGetMethodOffset(const char *clazz, const char *name, int argsCount) {
//    LOGI("Il2CppGetMethodOffset %s %s %d", clazz, name, argsCount);
    static std::unordered_map<std::string, void*> cache;
    std::string key = std::string(clazz) + "|" + name + "|" + std::to_string(argsCount);
    auto it = cache.find(key);
    if (it != cache.end()) {
        return it->second;
    }
    size_t size;
    void **assemblies = il2cpp_domain_get_assemblies(il2cpp_domain_get(), &size);
    for(int i = 0; i < size; ++i) {
        void *image = (void *)il2cpp_assembly_get_image(assemblies[i]);
        auto classCount = il2cpp_image_get_class_count(image);
        for (int j = 0; j < classCount; ++j) {
            Il2CppClass* klass = il2cpp_image_get_class(image, j);
            if (!klass) {
                continue;
            }
            const char *nameClazz = il2cpp_class_get_name(klass);
            if (strcmp(nameClazz, clazz) == 0) {
                void **method = (void**)il2cpp_class_get_method_from_name(klass, name, argsCount);
                if (method) {
                    cache[key] = *method;
                    return *method;
                }
            }

        }
    }
    LOGE("IL2Cpp::Il2CppGetMethodOffset %s %s %d not found\n", clazz, name, argsCount);
    return nullptr;
}
size_t IL2Cpp::Il2CppGetFieldOffset(const char *image, const char *namespaze, const char *clazz, const char *name) {
    static std::unordered_map<std::string, size_t> cache;
    std::string key = std::string(image) + "|" + namespaze + "|" + clazz + "|" + name;

    if (auto it = cache.find(key); it != cache.end())
        return it->second;

    if (auto* klass = Il2CppGetClassType(image, namespaze, clazz)) {
        if (auto* field = il2cpp_class_get_field_from_name(klass, name)) {
            size_t result = il2cpp_field_get_offset(field);
            return cache[key] = result;
        }
    }

    LOGE("IL2Cpp::Il2CppGetFieldOffset %s %s %s %s not found\n", image, namespaze, clazz, name);
    return static_cast<size_t>(-1);
}

size_t IL2Cpp::Il2CppGetFieldOffset(const char *namespaze, const char *clazz, const char *name) {
    static std::unordered_map<std::string, size_t> cache;
    std::string key = std::string(namespaze) + "|" + clazz + "|" + name;
    auto it = cache.find(key);
    if (it != cache.end()) {
        return it->second;
    }
    size_t size;
    void **assemblies = il2cpp_domain_get_assemblies(il2cpp_domain_get(), &size);
    for(int i = 0; i < size; ++i) {
        void *img = (void *)il2cpp_assembly_get_image(assemblies[i]);
        const char *img_name = il2cpp_image_get_name(img);
        Il2CppClass* klass = Il2CppGetClassType(img_name, namespaze, clazz);
        if (klass) {
            void *field = il2cpp_class_get_field_from_name(klass, name);
            if (!field) {
                return -1;
            }
            auto result = il2cpp_field_get_offset(field);
            cache[key] = result;
            return result;
        }
    }
    LOGE("Il2CppGetFieldOffset not found %s %s %s", namespaze, clazz, name);
    return -1;
}
size_t IL2Cpp::Il2CppGetFieldOffset(const char *clazz, const char *name) {
    static std::unordered_map<std::string, size_t> cache;
    std::string key = std::string(clazz) + "|" + name;
    auto it = cache.find(key);
    if (it != cache.end()) {
        return it->second;
    }
    size_t size;
    void **assemblies = il2cpp_domain_get_assemblies(il2cpp_domain_get(), &size);
    for(int i = 0; i < size; ++i) {
        void *image = (void *)il2cpp_assembly_get_image(assemblies[i]);
        auto classCount = il2cpp_image_get_class_count(image);
        for (int j = 0; j < classCount; ++j) {
            Il2CppClass* klass = il2cpp_image_get_class(image, j);
            if (!klass) {
                continue;
            }
            const char *nameClazz = il2cpp_class_get_name(klass);
            if (strcmp(nameClazz, clazz) == 0) {
                void *field = il2cpp_class_get_field_from_name(klass, name);
                if (!field) {
                    return -1;
                }
                auto result = il2cpp_field_get_offset(field);
                cache[key] = result;
                return result;
            }

        }
    }
    LOGE("IL2Cpp::Il2CppGetFieldOffset %s %s not found\n", clazz, name);
    return -1;
}




int is_surrogate(UTF16 uc) {
    return (uc - 0xd800u) < 2048u;
}

int is_high_surrogate(UTF16 uc) {
    return (uc & 0xfffffc00) == 0xd800;
}

int is_low_surrogate(UTF16 uc) {
    return (uc & 0xfffffc00) == 0xdc00;
}

UTF32 surrogate_to_utf32(UTF16 high, UTF16 low) {
    return (high << 10) + low - 0x35fdc00;
}

std::string utf16_to_utf8(const UTF16* source, size_t len) {
    std::u16string s(source, source + len);
    std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> convert;
    return convert.to_bytes(s);
}

const wchar_t* utf16_to_utf32(const UTF16* source, size_t len) {
	auto output = new UTF32[len + 1];

    for (int i = 0; i < len; i++) {
        const UTF16 uc = source[i];
        if (!is_surrogate(uc)) {
            output[i] = uc;
        }
        else {
            if (is_high_surrogate(uc) && is_low_surrogate(source[i]))
                output[i] = surrogate_to_utf32(uc, source[i]);
            else
                output[i] = L'?';
        }
    }

    output[len] = L'\0';
    return output;
}

std::string Il2CppString::CString() {
    return utf16_to_utf8(&this->start_char, this->length);
}

const wchar_t* Il2CppString::WCString() {
    return utf16_to_utf32(&this->start_char, this->length);
}

Il2CppString *Il2CppString::Create(const char *s) {
    return il2cpp_string_new(s);
}

Il2CppString *Il2CppString::Create(const wchar_t *s, int len) {
    return il2cpp_string_new_utf16(s, len);
}



void* IL2Cpp::Il2CppNewObject(const char *image, const char *namespaze, const char *clazz){
    Il2CppClass* klass = Il2CppGetClassType(image, namespaze, clazz);
    if (!klass) {
        return nullptr;
    }
    void* object = il2cpp_object_new(klass);
    il2cpp_runtime_object_init(object);
    return object;
}
void* IL2Cpp::Il2CppNewObject(const char *namespaze, const char *clazz) {
    static std::unordered_map<std::string, Il2CppClass*> cache;
    std::string key = std::string(namespaze) + "::" + clazz;

    auto it = cache.find(key);
    if (it != cache.end()) {
        void* obj = il2cpp_object_new(it->second);
        il2cpp_runtime_object_init(obj);
        return obj;
    }

    size_t size;
    void** assemblies = il2cpp_domain_get_assemblies(il2cpp_domain_get(), &size);
    for (int i = 0; i < size; ++i) {
        void* img = (void*)il2cpp_assembly_get_image(assemblies[i]);
        const char* img_name = il2cpp_image_get_name(img);
        Il2CppClass* klass = Il2CppGetClassType(img_name, namespaze, clazz);
        if (klass) {
            cache[key] = klass;
            void* obj = il2cpp_object_new(klass);
            il2cpp_runtime_object_init(obj);
            return obj;
        }
    }

    LOGE("Il2CppNewObject: namespaze: %s, clazz: %s", namespaze, clazz);
    return nullptr;
}



void* IL2Cpp::Il2CppRuntimeInvokeBase(const char *image, const char *namespaze, const char *clazz, const char *name, int argCount, void* object, void** args){
    Il2CppClass* klass = Il2CppGetClassType(image, namespaze, clazz);
    if (!klass) {
        LOGE("IL2Cpp::Il2CppRuntimeInvoke %s %s %s not found\n", image, namespaze, clazz);
        return nullptr;
    }
    MethodInfo* method = il2cpp_class_get_method_from_name(klass, name, argCount);
    if (!method) {
        LOGE("IL2Cpp::Il2CppRuntimeInvoke %s %s %s %s %d not found\n", image, namespaze, clazz, name, argCount);
        return nullptr;
    }
    LOGI("IL2Cpp::Il2CppRuntimeInvoke %s %s %s %s %d\n", image, namespaze, clazz, name, argCount);
    return il2cpp_runtime_invoke(method, object, args, nullptr);
}



void IL2Cpp::Il2CppRuntimeActionInvoke(void * action) {
    Il2CppClass *klass = *(Il2CppClass **) action;
    if (!klass) {
        LOGE("!klass");
        return;
    }
    void *iter = nullptr;
    while (auto method = il2cpp_class_get_methods(klass, &iter)) {
        if (!method->methodPointer) continue;
        if (strcmp(il2cpp_method_get_name(method), "Invoke") == 0) {
            void (*_Invoke)(...) = (void (*) (...)) method->methodPointer;
            _Invoke(action);
            return;
        }
    }
    LOGI("action: Invoke not found");
}

void IL2Cpp::CallListAdd(void* listInstance, void* newObject) {
    static std::unordered_map<Il2CppClass*, MethodInfo*> addMethodCache;
    Il2CppClass* klass = *(Il2CppClass**)listInstance;
    if (!klass) {
        LOGE("listInstance: !klass");
        return;
    }

    MethodInfo* addMethod = nullptr;
    auto it = addMethodCache.find(klass);
    if (it != addMethodCache.end()) {
        addMethod = it->second;
    } else {
        void* iter = nullptr;
        while (auto method = il2cpp_class_get_methods(klass, &iter)) {
            if (!method->methodPointer) continue;
            if (strcmp(il2cpp_method_get_name(method), "Add") == 0) {
                addMethodCache[klass] = method;
                addMethod = method;
                break;
            }
        }
    }

    if (addMethod) {
        void* args[1] = { newObject };
        il2cpp_runtime_invoke(addMethod, listInstance, args, nullptr);
    } else {
        LOGE("listInstance: Add not found");
    }
}

void IL2Cpp::Il2CppAttach(void *IL2Cpp_Handle) {
	while (!IL2Cpp_Handle) {
		IL2Cpp_Handle = dlopen("libil2cpp.so", 4);
        LOGD("IL2Cpp Handle: %p", IL2Cpp_Handle);
		sleep(1);
	}
    sleep(1);
    il2cpp_object_new = (void *(*)(void *)) dlsym(IL2Cpp_Handle, "il2cpp_object_new");
    il2cpp_runtime_object_init = (void (*)(void *)) dlsym(IL2Cpp_Handle, "il2cpp_runtime_object_init");
    il2cpp_runtime_invoke = (void *(*)(MethodInfo *, void *, void **, void *)) dlsym(IL2Cpp_Handle, "il2cpp_runtime_invoke");
    il2cpp_class_get_name = (const char *(*)(Il2CppClass *)) dlsym(IL2Cpp_Handle, "il2cpp_class_get_name");
    il2cpp_class_get_namespace = (const char *(*)(Il2CppClass *)) dlsym(IL2Cpp_Handle, "il2cpp_class_get_namespace");
    il2cpp_method_get_name = (const char *(*)(MethodInfo *)) dlsym(IL2Cpp_Handle, "il2cpp_method_get_name");
    il2cpp_image_get_class = (Il2CppClass *(*)(void *, size_t)) dlsym(IL2Cpp_Handle, "il2cpp_image_get_class");
    il2cpp_image_get_class_count = (size_t (*)(const void *)) dlsym(IL2Cpp_Handle, "il2cpp_image_get_class_count");
    il2cpp_is_vm_thread = (bool (*)(void *)) dlsym(IL2Cpp_Handle, "il2cpp_is_vm_thread");
	il2cpp_domain_get_assemblies = (void **(*)(const void *, size_t *)) dlsym(IL2Cpp_Handle, "il2cpp_domain_get_assemblies");
	il2cpp_string_new = (Il2CppString *(*)(const char *)) dlsym(IL2Cpp_Handle, "il2cpp_string_new");
    il2cpp_string_new_utf16 = (Il2CppString *(*)(const wchar_t *, int32_t)) dlsym(IL2Cpp_Handle, "il2cpp_string_new_utf16");
	il2cpp_domain_get = (void *(*)()) dlsym(IL2Cpp_Handle, "il2cpp_domain_get");
    il2cpp_assembly_get_image = (const void *(*)(const void *)) dlsym(IL2Cpp_Handle, "il2cpp_assembly_get_image");
	il2cpp_image_get_name = (const char *(*)(const void *)) dlsym(IL2Cpp_Handle, "il2cpp_image_get_name");
    il2cpp_class_from_name = (Il2CppClass* (*)(const void*, const char*, const char *)) dlsym(IL2Cpp_Handle, "il2cpp_class_from_name");
    il2cpp_class_get_field_from_name = (Il2CppClass* (*)(Il2CppClass*, const char *)) dlsym(IL2Cpp_Handle, "il2cpp_class_get_field_from_name");
    il2cpp_field_static_get_value = (void (*)(void*, void *)) dlsym(IL2Cpp_Handle, "il2cpp_field_static_get_value");
	il2cpp_field_static_set_value = (void (*)(void*, void *)) dlsym(IL2Cpp_Handle, "il2cpp_field_static_set_value");
    il2cpp_class_get_method_from_name = (MethodInfo* (*)(Il2CppClass *, const char*, int)) dlsym(IL2Cpp_Handle, "il2cpp_class_get_method_from_name");
    il2cpp_class_get_methods = (MethodInfo* (*)(Il2CppClass *, void**)) dlsym(IL2Cpp_Handle, "il2cpp_class_get_methods");
    il2cpp_class_get_fields = (void* (*)(Il2CppClass *, void**)) dlsym(IL2Cpp_Handle, "il2cpp_class_get_fields");
    il2cpp_field_get_offset = (size_t (*)(void *)) dlsym(IL2Cpp_Handle, "il2cpp_field_get_offset");
    il2cpp_method_get_param_count = (size_t (*)(MethodInfo *)) dlsym(IL2Cpp_Handle, "il2cpp_method_get_param_count");
    il2cpp_method_get_param = (const Il2CppType* (*)(const MethodInfo * method, int index)) dlsym(IL2Cpp_Handle, "il2cpp_method_get_param");
    il2cpp_class_get_type = (Il2CppType* (*)(Il2CppClass *)) dlsym(IL2Cpp_Handle, "il2cpp_class_get_type");
    il2cpp_class_from_type = (Il2CppClass* (*)(const Il2CppType *)) dlsym(IL2Cpp_Handle, "il2cpp_class_from_type");
    il2cpp_object_get_class = (Il2CppClass* (*)(const Il2CppObject*)) dlsym(IL2Cpp_Handle, "il2cpp_object_get_class");
    il2cpp_field_get_type = (const Il2CppType* (*)(void *)) dlsym(IL2Cpp_Handle, "il2cpp_field_get_type");
    il2cpp_method_get_return_type = (const Il2CppType* (*)(MethodInfo *)) dlsym(IL2Cpp_Handle, "il2cpp_method_get_return_type");
    dlclose(IL2Cpp_Handle);
    sleep(1);
    while (!il2cpp_is_vm_thread(nullptr)) {
        LOGD("Waiting for il2cpp to attach");
        sleep(1);
    }
}
