/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once

#include "deskflow/KeyTypes.h"

#include <array>
#include <cstddef>

inline constexpr uint32_t kReturnTypingText = 1u << 0;
inline constexpr uint32_t kReturnTypingClipboardHistory = 1u << 1;
inline constexpr uint32_t kReturnTypingShortcuts = 1u << 2;
inline constexpr uint32_t kReturnTypingInputKeys = 1u << 3;
inline constexpr uint32_t kReturnTypingAltShortcuts = 1u << 4;

inline constexpr KeyID kReturnTypingClipboardHistoryCode = 1;
inline constexpr KeyID kReturnTypingShortcutCodeBase = 0xf100;
inline constexpr KeyID kReturnTypingLetterCodeBase = 0xf200;
inline constexpr KeyID kReturnTypingAltCodeBase = 0xf400;
inline constexpr KeyID kReturnTypingFnKey = 0xe0fe;

struct ReturnTypingShortcut
{
  KeyID macKey;
  KeyModifierMask macModifiers;
  KeyID windowsKey;
  KeyModifierMask windowsModifiers;
  uint32_t capability = kReturnTypingShortcuts;

  constexpr bool acceptsRepeat() const
  {
    return macModifiers == 0 && (macKey == kKeyLeft || macKey == kKeyRight || macKey == kKeyUp || macKey == kKeyDown);
  }
};

// The first row keeps the original clipboard history code. Append new rows to preserve the wire codes.
inline constexpr auto kReturnTypingShortcutMap = std::to_array<ReturnTypingShortcut>({
    {'v', KeyModifierSuper, 'v', KeyModifierSuper},
    {'v', KeyModifierControl, 'v', KeyModifierControl},
    {'v', KeyModifierSuper | KeyModifierShift, 'v', KeyModifierControl | KeyModifierShift},
    {'c', KeyModifierSuper, 'c', KeyModifierControl},
    {'x', KeyModifierSuper, 'x', KeyModifierControl},
    {'a', KeyModifierSuper, 'a', KeyModifierControl},
    {'z', KeyModifierSuper, 'z', KeyModifierControl},
    {'z', KeyModifierSuper | KeyModifierShift, 'y', KeyModifierControl},
    {'s', KeyModifierSuper, 's', KeyModifierControl},
    {'s', KeyModifierSuper | KeyModifierShift, 's', KeyModifierControl | KeyModifierShift},
    {'f', KeyModifierSuper, 'f', KeyModifierControl},
    {'g', KeyModifierSuper, 'g', KeyModifierControl},
    {'p', KeyModifierSuper, 'p', KeyModifierControl},
    {'o', KeyModifierSuper, 'o', KeyModifierControl},
    {'n', KeyModifierSuper, 'n', KeyModifierControl},
    {'n', KeyModifierSuper | KeyModifierShift, 'n', KeyModifierControl | KeyModifierShift},
    {'t', KeyModifierSuper, 't', KeyModifierControl},
    {'t', KeyModifierSuper | KeyModifierShift, 't', KeyModifierControl | KeyModifierShift},
    {'w', KeyModifierSuper, 'w', KeyModifierControl},
    {'l', KeyModifierSuper, 'l', KeyModifierControl},
    {'r', KeyModifierSuper, 'r', KeyModifierControl},
    {'=', KeyModifierSuper, '=', KeyModifierControl},
    {'-', KeyModifierSuper, '-', KeyModifierControl},
    {'0', KeyModifierSuper, '0', KeyModifierControl},
    {kKeyTab, KeyModifierAlt, kKeyTab, KeyModifierAlt},
    {kKeyTab, KeyModifierAlt | KeyModifierShift, kKeyLeftTab, KeyModifierAlt | KeyModifierShift},
    {kKeyTab, KeyModifierSuper | KeyModifierAlt, kKeyTab, KeyModifierSuper},
    {'e', KeyModifierSuper | KeyModifierAlt, 'e', KeyModifierSuper},
    {'d', KeyModifierSuper | KeyModifierAlt, 'd', KeyModifierSuper},
    {'s', KeyModifierSuper | KeyModifierAlt, 's', KeyModifierSuper},
    {'i', KeyModifierSuper | KeyModifierAlt, 'i', KeyModifierSuper},
    {'r', KeyModifierSuper | KeyModifierAlt, 'r', KeyModifierSuper},
    {'w', KeyModifierSuper | KeyModifierAlt, kKeyF4, KeyModifierAlt},
    {}, // Retired Snipping Tool shortcut. Keep its wire code reserved.
    {kKeyTab, 0, kKeyTab, 0},
    {kKeyTab, KeyModifierShift, kKeyLeftTab, KeyModifierShift},
    {kKeyEscape, 0, kKeyEscape, 0},
    {kKeyLeft, 0, kKeyLeft, 0},
    {kKeyRight, 0, kKeyRight, 0},
    {kKeyUp, 0, kKeyUp, 0},
    {kKeyDown, 0, kKeyDown, 0},
    {kKeyHome, 0, kKeyHome, 0},
    {kKeyEnd, 0, kKeyEnd, 0},
    {kKeyPageUp, 0, kKeyPageUp, 0},
    {kKeyPageDown, 0, kKeyPageDown, 0},
    {}, // Retired Option+1 screenshot mapping. Keep its wire code reserved.
    {kReturnTypingFnKey, 0, ' ', KeyModifierSuper, kReturnTypingInputKeys},
    {kKeyCapsLock, 0, kKeyCapsLock, 0, kReturnTypingInputKeys},
    {kKeyAlt_L, 0, kKeyAlt_L, KeyModifierAlt, kReturnTypingAltShortcuts},
});

constexpr const ReturnTypingShortcut *returnTypingShortcut(KeyID code, uint32_t options)
{
  if (code == kReturnTypingClipboardHistoryCode && (options & kReturnTypingClipboardHistory) != 0) {
    return &kReturnTypingShortcutMap.front();
  }
  if (code >= kReturnTypingShortcutCodeBase &&
      code - kReturnTypingShortcutCodeBase < kReturnTypingShortcutMap.size() - 1) {
    const auto &shortcut = kReturnTypingShortcutMap[code - kReturnTypingShortcutCodeBase + 1];
    return shortcut.macKey != kKeyNone && (options & shortcut.capability) != 0 ? &shortcut : nullptr;
  }
  return nullptr;
}

inline constexpr auto kReturnTypingAltSpecialKeys = std::to_array<KeyID>({
    kKeyTab, kKeyReturn, kKeyBackSpace, kKeyDelete, kKeyEscape, kKeyLeft, kKeyRight, kKeyUp, kKeyDown,
    kKeyHome, kKeyEnd, kKeyPageUp, kKeyPageDown, kKeyF1, kKeyF2, kKeyF3, kKeyF4, kKeyF5, kKeyF6,
    kKeyF7, kKeyF8, kKeyF9, kKeyF10, kKeyF11, kKeyF12,
});
inline constexpr KeyID kReturnTypingAltKeyStride = 128;
inline constexpr KeyModifierMask kReturnTypingAltExtraModifiers = KeyModifierShift | KeyModifierControl;
static_assert(kReturnTypingAltSpecialKeys.size() <= ' ');

constexpr KeyID returnTypingAltCode(KeyID key, KeyModifierMask mask, uint32_t options)
{
  if ((options & kReturnTypingAltShortcuts) == 0 || (mask & KeyModifierAlt) == 0 ||
      (mask & ~(KeyModifierAlt | kReturnTypingAltExtraModifiers)) != 0) {
    return kKeyNone;
  }
  const auto modifierOffset = (mask & kReturnTypingAltExtraModifiers) * kReturnTypingAltKeyStride;
  if (key >= ' ' && key <= '~') {
    return kReturnTypingAltCodeBase + modifierOffset + key;
  }
  for (KeyID i = 0; i < kReturnTypingAltSpecialKeys.size(); ++i) {
    if (kReturnTypingAltSpecialKeys[i] == key) {
      return kReturnTypingAltCodeBase + modifierOffset + i;
    }
  }
  return kKeyNone;
}

constexpr KeyID returnTypingAltKey(KeyID code, uint32_t options)
{
  if ((options & kReturnTypingAltShortcuts) == 0 || code < kReturnTypingAltCodeBase ||
      code >= kReturnTypingAltCodeBase + (kReturnTypingAltExtraModifiers + 1) * kReturnTypingAltKeyStride) {
    return kKeyNone;
  }
  const auto slot = (code - kReturnTypingAltCodeBase) % kReturnTypingAltKeyStride;
  if (slot < kReturnTypingAltSpecialKeys.size()) {
    return kReturnTypingAltSpecialKeys[slot];
  }
  return slot >= ' ' && slot <= '~' ? slot : kKeyNone;
}

constexpr KeyModifierMask returnTypingAltModifiers(KeyID code)
{
  return KeyModifierAlt | ((code - kReturnTypingAltCodeBase) / kReturnTypingAltKeyStride);
}

constexpr KeyID returnTypingShortcutCode(KeyID key, KeyModifierMask modifiers, uint32_t options)
{
  if (key == kKeyNone) {
    return kKeyNone;
  }
  if (key == 'v' && modifiers == KeyModifierSuper && (options & kReturnTypingShortcuts) != 0) {
    modifiers = KeyModifierControl;
  }
  for (std::size_t i = 0; i < kReturnTypingShortcutMap.size(); ++i) {
    const auto &shortcut = kReturnTypingShortcutMap[i];
    if (shortcut.macKey == key && shortcut.macModifiers == modifiers) {
      const auto code = i == 0 ? kReturnTypingClipboardHistoryCode : kReturnTypingShortcutCodeBase + KeyID(i - 1);
      return returnTypingShortcut(code, options) ? code : kKeyNone;
    }
  }
  return kKeyNone;
}

// With the new input keys, letters represent Shift on the Mac and Caps Lock on Windows.
constexpr KeyID returnTypingEncodeLetter(KeyID key, bool shifted, uint32_t options)
{
  if ((options & kReturnTypingInputKeys) == 0) {
    return key;
  }
  if (key >= 'A' && key <= 'Z') {
    key += 'a' - 'A';
  }
  if (key >= 'a' && key <= 'z') {
    return kReturnTypingLetterCodeBase + (shifted ? 26 : 0) + (key - 'a');
  }
  return key;
}

constexpr KeyID returnTypingDecodeLetter(KeyID code, bool capsLock, uint32_t options)
{
  if ((options & kReturnTypingInputKeys) == 0 || code < kReturnTypingLetterCodeBase ||
      code >= kReturnTypingLetterCodeBase + 52) {
    return kKeyNone;
  }
  const auto index = code - kReturnTypingLetterCodeBase;
  const bool uppercase = (index >= 26) != capsLock;
  return (uppercase ? 'A' : 'a') + index % 26;
}

constexpr bool returnTypingCodeOffered(KeyID code, uint32_t options)
{
  return ((options & kReturnTypingText) != 0 && isReturnTypingKey(code)) ||
         returnTypingShortcut(code, options) != nullptr || returnTypingDecodeLetter(code, false, options) != kKeyNone ||
         returnTypingAltKey(code, options) != kKeyNone;
}
