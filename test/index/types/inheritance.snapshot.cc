  // extra-args: -std=c++17
//^^^^^^^^^^^^^^^^^^^^^^^^^ definition [..] `<file>/inheritance.cc`/
  
  struct MonoBase {};
//       ^^^^^^^^ definition [..] MonoBase#
  
  struct MonoDerived: MonoBase {};
//       ^^^^^^^^^^^ definition [..] MonoDerived#
//       relation implementation+reference [..] MonoBase#
//                    ^^^^^^^^ reference [..] MonoBase#
  
  struct MonoDerivedTwice: MonoDerived {};
//       ^^^^^^^^^^^^^^^^ definition [..] MonoDerivedTwice#
//       relation implementation [..] MonoBase#
//       relation implementation+reference [..] MonoDerived#
//                         ^^^^^^^^^^^ reference [..] MonoDerived#
  
  template <typename T>
//                   ^ definition local 0
  struct TemplatedBase {};
//       ^^^^^^^^^^^^^ definition [..] TemplatedBase#
  
  template <typename T>
//                   ^ definition local 1
  struct TemplatedDerived: TemplatedBase<T> {};
//       ^^^^^^^^^^^^^^^^ definition [..] TemplatedDerived#
//       relation implementation+reference [..] TemplatedBase#
//                         ^^^^^^^^^^^^^ reference [..] TemplatedBase#
//                                       ^ reference local 1
  
  struct DerivedFromInstantiation: TemplatedBase<int> {};
//       ^^^^^^^^^^^^^^^^^^^^^^^^ definition [..] DerivedFromInstantiation#
//       relation implementation+reference [..] TemplatedBase#
//                                 ^^^^^^^^^^^^^ reference [..] TemplatedBase#
  
  template <typename T>
//                   ^ definition local 2
  struct SpecializedBase {};
//       ^^^^^^^^^^^^^^^ definition [..] SpecializedBase#
  
  template <>
  struct SpecializedBase<int> {};
//       ^^^^^^^^^^^^^^^ reference [..] SpecializedBase#
//       ^^^^^^^^^^^^^^^ definition (specialization) [..] SpecializedBase#
  
  template <typename T>
//                   ^ definition local 3
  struct SpecializedDerived: SpecializedBase<T> {};
//       ^^^^^^^^^^^^^^^^^^ definition [..] SpecializedDerived#
//       relation implementation+reference [..] SpecializedBase#
//                           ^^^^^^^^^^^^^^^ reference [..] SpecializedBase#
//                                           ^ reference local 3
  
  struct DerivedFromSpecialization: SpecializedBase<int> {};
//       ^^^^^^^^^^^^^^^^^^^^^^^^^ definition [..] DerivedFromSpecialization#
//       relation implementation+reference [..] SpecializedBase#
//                                  ^^^^^^^^^^^^^^^ reference [..] SpecializedBase#
  
  template <typename T>
//                   ^ definition local 4
  struct CrtpBase { T *t; };
//       ^^^^^^^^ definition [..] CrtpBase#
//                  ^ reference local 4
//                     ^ definition [..] CrtpBase#t.
  
  struct CrtpDerivedMono: CrtpBase<CrtpDerivedMono> {};
//       ^^^^^^^^^^^^^^^ definition [..] CrtpDerivedMono#
//       relation implementation+reference [..] CrtpBase#
//                        ^^^^^^^^ reference [..] CrtpBase#
//                                 ^^^^^^^^^^^^^^^ reference [..] CrtpDerivedMono#
  
  template <typename T>
//                   ^ definition local 5
  struct CrtpDerivedTemplated: CrtpBase<CrtpDerivedTemplated<T>> {};
//       ^^^^^^^^^^^^^^^^^^^^ definition [..] CrtpDerivedTemplated#
//       relation implementation+reference [..] CrtpBase#
//                             ^^^^^^^^ reference [..] CrtpBase#
//                                      ^^^^^^^^^^^^^^^^^^^^ reference [..] CrtpDerivedTemplated#
//                                                           ^ reference local 5
  
  template <typename T>
//                   ^ definition local 6
  struct DerivedFromTemplateParam: T {};
//       ^^^^^^^^^^^^^^^^^^^^^^^^ definition [..] DerivedFromTemplateParam#
//                                 ^ reference local 6
  
  template <template <typename> typename H>
//                                       ^ definition local 7
  struct DerivedFromTemplateTemplateParam: H<int> {};
//       ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^ definition [..] DerivedFromTemplateTemplateParam#
//                                         ^ reference local 7
  
  template <bool, class T> struct BaseWithOnlySpecializations;
//                      ^ definition local 8
//                                ^^^^^^^^^^^^^^^^^^^^^^^^^^^ declaration [..] BaseWithOnlySpecializations#
  
  template <class T>
//                ^ definition (specialization) local 9
  struct BaseWithOnlySpecializations<false, T> {};
//       ^^^^^^^^^^^^^^^^^^^^^^^^^^^ definition (specialization) [..] BaseWithOnlySpecializations#
//                                          ^ reference local 9
  
  template <class T>
//                ^ definition local 10
  struct DerivedFromBasedWithOnlySpecialization: public BaseWithOnlySpecializations<false, T> {};
//       ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^ definition [..] DerivedFromBasedWithOnlySpecialization#
//       relation implementation+reference [..] BaseWithOnlySpecializations#
//                                                      ^^^^^^^^^^^^^^^^^^^^^^^^^^^ reference [..] BaseWithOnlySpecializations#
//                                                                                         ^ reference local 10
  
  template <typename T>
//                   ^ definition local 11
  struct DerivedFromSelf: DerivedFromSelf<T *> {};
//       ^^^^^^^^^^^^^^^ definition [..] DerivedFromSelf#
//                        ^^^^^^^^^^^^^^^ reference [..] DerivedFromSelf#
//                                        ^ reference local 11
  
  template <>
  struct DerivedFromSelf<int *> {};
//       ^^^^^^^^^^^^^^^ reference [..] DerivedFromSelf#
//       ^^^^^^^^^^^^^^^ definition (specialization) [..] DerivedFromSelf#
  
  void useDerivedFromSelf() {
//     ^^^^^^^^^^^^^^^^^^ definition [..] useDerivedFromSelf(49f6e7a06ebc5aa8).
      DerivedFromSelf<int> x;
//    ^^^^^^^^^^^^^^^ reference [..] DerivedFromSelf#
//                         ^ definition local 12
      (void)x;
//          ^ reference local 12
  }
  // Direct vs transitive bases (see NOTE(def: direct-base-relationship)).
  
  struct VBase {};
//       ^^^^^ definition [..] VBase#
  struct VLeft: virtual VBase {};
//       ^^^^^ definition [..] VLeft#
//       relation implementation+reference [..] VBase#
//                      ^^^^^ reference [..] VBase#
  struct VRight: virtual VBase {};
//       ^^^^^^ definition [..] VRight#
//       relation implementation+reference [..] VBase#
//                       ^^^^^ reference [..] VBase#
  struct VDiamond: VLeft, VRight {};
//       ^^^^^^^^ definition [..] VDiamond#
//       relation implementation [..] VBase#
//       relation implementation+reference [..] VLeft#
//       relation implementation+reference [..] VRight#
//                 ^^^^^ reference [..] VLeft#
//                        ^^^^^^ reference [..] VRight#
  
  struct NvBase {};
//       ^^^^^^ definition [..] NvBase#
  struct NvLeft: NvBase {};
//       ^^^^^^ definition [..] NvLeft#
//       relation implementation+reference [..] NvBase#
//               ^^^^^^ reference [..] NvBase#
  struct NvRight: NvBase {};
//       ^^^^^^^ definition [..] NvRight#
//       relation implementation+reference [..] NvBase#
//                ^^^^^^ reference [..] NvBase#
  struct NvDiamond: NvLeft, NvRight {};
//       ^^^^^^^^^ definition [..] NvDiamond#
//       relation implementation [..] NvBase#
//       relation implementation+reference [..] NvLeft#
//       relation implementation+reference [..] NvRight#
//                  ^^^^^^ reference [..] NvLeft#
//                          ^^^^^^^ reference [..] NvRight#
  
  // NvBase is both a direct base and an ancestor through NvLeft.
  struct DirectAndTransitive: NvBase, NvLeft {};
//       ^^^^^^^^^^^^^^^^^^^ definition [..] DirectAndTransitive#
//       relation implementation+reference [..] NvBase#
//       relation implementation+reference [..] NvLeft#
//                            ^^^^^^ reference [..] NvBase#
//                                    ^^^^^^ reference [..] NvLeft#
  
  using AliasedBase = MonoBase;
//      ^^^^^^^^^^^ definition [..] AliasedBase#
//                    ^^^^^^^^ reference [..] MonoBase#
  typedef MonoDerived TypedefedBase;
//        ^^^^^^^^^^^ reference [..] MonoDerived#
//                    ^^^^^^^^^^^^^ definition [..] TypedefedBase#
  struct DerivedFromAlias: AliasedBase {};
//       ^^^^^^^^^^^^^^^^ definition [..] DerivedFromAlias#
//       relation implementation+reference [..] MonoBase#
//                         ^^^^^^^^^^^ reference [..] AliasedBase#
  struct DerivedFromTypedef: TypedefedBase {};
//       ^^^^^^^^^^^^^^^^^^ definition [..] DerivedFromTypedef#
//       relation implementation [..] MonoBase#
//       relation implementation+reference [..] MonoDerived#
//                           ^^^^^^^^^^^^^ reference [..] TypedefedBase#
