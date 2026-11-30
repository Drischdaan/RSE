// Raven Storm Studio @ 2026. All Rights Reserved.

#pragma once

#define _INNER_RSE_JOIN1(A, B) A##B
#define _INNER_RSE_JOIN2(A, B) _INNER_RSE_JOIN1(A, B)
#define RSE_JOIN(A, B) _INNER_RSE_JOIN2(A, B)

#define _INNER_RSE_STRINGIFY1(X) #X
#define _INNER_RSE_STRINGIFY2(X) _INNER_RSE_STRINGIFY1(X)
#define RSE_STRINGIFY(X) _INNER_RSE_STRINGIFY2(X)

#define RSE_NOOP() (void)0
#define RSE_NOOP_EXPR(Expression) (void)Expression

#ifdef __FUNCSIG__
#  define RSE_CURRENT_FUNCTION __FUNCSIG__
#else
#  define RSE_CURRENT_FUNCTION __FUNCTION__
#endif

namespace RSE::Private
{
  consteval const char* GetFileName(const char* Path)
  {
    const char* FileName = Path;
    for (const char* Character = Path; *Character != '\0'; ++Character)
    {
      if (*Character == '/' || *Character == '\\')
      {
        FileName = Character + 1;
      }
    }
    return FileName;
  }
}

#define RSE_FILE_NAME (::RSE::Private::GetFileName(__FILE__))

#define RSE_CLASS_DELETE_COPY_CONSTRUCTOR(Class) Class(const Class&) = delete;
#define RSE_CLASS_DELETE_MOVE_CONSTRUCTOR(Class) Class(Class&&) = delete;

#define RSE_CLASS_DELETE_COPY_OPERATOR(Class) Class& operator=(const Class&) = delete;
#define RSE_CLASS_DELETE_MOVE_OPERATOR(Class) Class& operator=(Class&&) = delete;

#define RSE_CLASS_DELETE_COPY(Class)       \
  RSE_CLASS_DELETE_COPY_CONSTRUCTOR(Class) \
  RSE_CLASS_DELETE_COPY_OPERATOR(Class)

#define RSE_CLASS_DELETE_MOVE(Class)       \
  RSE_CLASS_DELETE_MOVE_CONSTRUCTOR(Class) \
  RSE_CLASS_DELETE_MOVE_OPERATOR(Class)

#define RSE_CLASS_DELETE_COPY_MOVE(Class) \
  RSE_CLASS_DELETE_COPY(Class)            \
  RSE_CLASS_DELETE_MOVE(Class)
