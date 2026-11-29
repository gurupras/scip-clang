// extra-args: -std=c++17

struct MonoBase {};

struct MonoDerived: MonoBase {};

struct MonoDerivedTwice: MonoDerived {};

template <typename T>
struct TemplatedBase {};

template <typename T>
struct TemplatedDerived: TemplatedBase<T> {};

struct DerivedFromInstantiation: TemplatedBase<int> {};

template <typename T>
struct SpecializedBase {};

template <>
struct SpecializedBase<int> {};

template <typename T>
struct SpecializedDerived: SpecializedBase<T> {};

struct DerivedFromSpecialization: SpecializedBase<int> {};

template <typename T>
struct CrtpBase { T *t; };

struct CrtpDerivedMono: CrtpBase<CrtpDerivedMono> {};

template <typename T>
struct CrtpDerivedTemplated: CrtpBase<CrtpDerivedTemplated<T>> {};

template <typename T>
struct DerivedFromTemplateParam: T {};

template <template <typename> typename H>
struct DerivedFromTemplateTemplateParam: H<int> {};

template <bool, class T> struct BaseWithOnlySpecializations;

template <class T>
struct BaseWithOnlySpecializations<false, T> {};

template <class T>
struct DerivedFromBasedWithOnlySpecialization: public BaseWithOnlySpecializations<false, T> {};

template <typename T>
struct DerivedFromSelf: DerivedFromSelf<T *> {};

template <>
struct DerivedFromSelf<int *> {};

void useDerivedFromSelf() {
    DerivedFromSelf<int> x;
    (void)x;
}
// Direct vs transitive bases (see NOTE(def: direct-base-relationship)).

struct VBase {};
struct VLeft: virtual VBase {};
struct VRight: virtual VBase {};
struct VDiamond: VLeft, VRight {};

struct NvBase {};
struct NvLeft: NvBase {};
struct NvRight: NvBase {};
struct NvDiamond: NvLeft, NvRight {};

// NvBase is both a direct base and an ancestor through NvLeft.
struct DirectAndTransitive: NvBase, NvLeft {};

using AliasedBase = MonoBase;
typedef MonoDerived TypedefedBase;
struct DerivedFromAlias: AliasedBase {};
struct DerivedFromTypedef: TypedefedBase {};
