/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2025 Chris Rizzitello <sithlord48@gmail.com>
 * SPDX-FileCopyrightText: (C) 2014 - 2016 Synergy App Ltd
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "ServerTests.h"

#include "deskflow/KeyTypes.h"
#include "deskflow/ReturnTyping.h"
#include "server/Server.h"

void ServerTests::SwitchToComputerInfo_alloc_computer()
{
  auto actual = new Server::SwitchToComputerInfo("test");
  QCOMPARE(actual->m_computer, "test");
  delete actual;
}

void ServerTests::KeyboardBroadcastInfo_alloc_stateAndComputers()
{
  auto info = new Server::KeyboardBroadcastInfo(Server::KeyboardBroadcastInfo::State::kOn, "test");
  QCOMPARE(info->m_state, Server::KeyboardBroadcastInfo::State::kOn);
  QCOMPARE(info->m_computers, "test");
  delete info;
}

void ServerTests::returnTypingAcceptsOnlyTextKeys()
{
  QVERIFY(isReturnTypingKey(' '));
  QVERIFY(isReturnTypingKey('A'));
  QVERIFY(isReturnTypingKey('~'));
  QVERIFY(isReturnTypingKey(kKeyBackSpace));
  QVERIFY(isReturnTypingKey(kKeyReturn));
  QVERIFY(!isReturnTypingKey(kKeyNone));
  QVERIFY(!isReturnTypingKey(kKeyDelete));
  QVERIFY(!isReturnTypingKey(kKeyControl_L));
  QVERIFY(!isReturnTypingKey(0x4E2D));
}

void ServerTests::returnTypingClipboardHistoryRequiresAnOffer()
{
  constexpr auto clipboardHistory = kReturnTypingClipboardHistoryCode;
  QVERIFY(!returnTypingCodeOffered(clipboardHistory, 0));
  QVERIFY(!returnTypingCodeOffered(clipboardHistory, kReturnTypingText));
  QVERIFY(returnTypingCodeOffered(clipboardHistory, kReturnTypingText | kReturnTypingClipboardHistory));
  QVERIFY(returnTypingCodeOffered('v', kReturnTypingText));
  QVERIFY(!returnTypingCodeOffered(kKeySuper_L, kReturnTypingText | kReturnTypingClipboardHistory));
}

void ServerTests::returnTypingShortcutsMatchExactChords()
{
  constexpr auto previous = kReturnTypingText | kReturnTypingClipboardHistory;
  constexpr auto existing = previous | kReturnTypingShortcuts;
  constexpr auto inputKeys = existing | kReturnTypingInputKeys;
  constexpr auto alt = inputKeys | kReturnTypingAltShortcuts;
  constexpr auto current = alt | kReturnTypingMappedModifiers;
  QCOMPARE(returnTypingShortcutCode('v', KeyModifierSuper, previous), kReturnTypingClipboardHistoryCode);
  QCOMPARE(returnTypingShortcutCode('c', KeyModifierSuper, previous), kKeyNone);
  QCOMPARE(returnTypingShortcutCode(kKeyTab, KeyModifierSuper, current), kKeyNone);
  QCOMPARE(returnTypingShortcutCode(kKeyTab, KeyModifierAlt | KeyModifierControl, current), kKeyNone);
  QCOMPARE(returnTypingShortcutCode('q', KeyModifierSuper, current), kKeyNone);
  QCOMPARE(returnTypingShortcutCode('c', 0, current), kKeyNone);

  for (std::size_t i = 1; i < kReturnTypingShortcutMap.size(); ++i) {
    const auto &expected = kReturnTypingShortcutMap[i];
    if (expected.macKey == kKeyNone) {
      QVERIFY(!returnTypingCodeOffered(kReturnTypingShortcutCodeBase + KeyID(i - 1), current));
      continue;
    }
    const auto code = returnTypingShortcutCode(expected.macKey, expected.macModifiers, current);
    QVERIFY(code != kKeyNone);
    QVERIFY(!isReturnTypingKey(code));
    QCOMPARE(returnTypingShortcut(code, current), &expected);
    QVERIFY(!returnTypingCodeOffered(code, 0));
  }
  const auto pasteCode = returnTypingShortcutCode('v', KeyModifierControl, current);
  QCOMPARE(returnTypingShortcutCode('v', KeyModifierSuper, current), pasteCode);
  QCOMPARE(returnTypingShortcut(pasteCode, current)->windowsModifiers, KeyModifierControl);
  QCOMPARE(returnTypingShortcut(kReturnTypingClipboardHistoryCode, current)->windowsModifiers, KeyModifierSuper);
  QCOMPARE(returnTypingShortcutCode('1', KeyModifierAlt, existing), kKeyNone);
  QCOMPARE(returnTypingShortcutCode('1', KeyModifierAlt, current), kKeyNone);
  const auto altOne = returnTypingAltCode('1', KeyModifierAlt, current);
  QCOMPARE(returnTypingAltKey(altOne, current), KeyID('1'));
  QCOMPARE(returnTypingAltModifiers(altOne), KeyModifierAlt);
  QVERIFY(!returnTypingCodeOffered(altOne, inputKeys));
  constexpr auto shiftedAlt = KeyModifierAlt | KeyModifierShift | KeyModifierControl;
  const auto altF4 = returnTypingAltCode(kKeyF4, shiftedAlt, current);
  QCOMPARE(returnTypingAltKey(altF4, current), kKeyF4);
  QCOMPARE(returnTypingAltModifiers(altF4), shiftedAlt);
  QCOMPARE(returnTypingAltCode('a', KeyModifierAlt | KeyModifierSuper, current), kKeyNone);
  QVERIFY(!returnTypingCodeOffered(kReturnTypingAltCodeBase + 127, current));
  const auto copy = returnTypingMappedCode('c', KeyModifierSuper, current);
  QCOMPARE(returnTypingMappedKey(copy, current), KeyID('c'));
  QCOMPARE(returnTypingMappedModifiers(copy), KeyModifierControl);
  QVERIFY(!returnTypingCodeOffered(copy, alt));
  const auto explorer = returnTypingMappedCode('e', KeyModifierControl, current);
  QCOMPARE(returnTypingMappedKey(explorer, current), KeyID('e'));
  QCOMPARE(returnTypingMappedModifiers(explorer), KeyModifierSuper);
  const auto reverseSwitch = returnTypingMappedCode(kKeyTab, KeyModifierAlt | KeyModifierShift, current);
  QCOMPARE(returnTypingMappedKey(reverseSwitch, current), kKeyLeftTab);
  QCOMPARE(returnTypingMappedModifiers(reverseSwitch), KeyModifierAlt | KeyModifierShift);
  const auto forwardDelete = returnTypingShortcutCode(kKeyDelete, 0, current);
  QVERIFY(returnTypingCodeOffered(forwardDelete, current));
  QCOMPARE(returnTypingShortcut(forwardDelete, current)->windowsKey, kKeyDelete);
  QVERIFY(!returnTypingCodeOffered(forwardDelete, alt));
  QCOMPARE(returnTypingMappedCode('a', KeyModifierShift, current), kKeyNone);
  QCOMPARE(returnTypingShortcutCode(kReturnTypingFnKey, 0, existing), kKeyNone);
  QCOMPARE(returnTypingShortcutCode(kKeyCapsLock, 0, existing), kKeyNone);
  QVERIFY(!returnTypingCodeOffered(kReturnTypingShortcutCodeBase + kReturnTypingShortcutMap.size(), current));
  QVERIFY(!returnTypingCodeOffered(kKeyDelete, current));
}

void ServerTests::returnTypingLettersHonorWindowsCapsLock()
{
  constexpr auto enabled = kReturnTypingText | kReturnTypingInputKeys;
  const auto unshifted = returnTypingEncodeLetter('A', false, enabled);
  const auto shifted = returnTypingEncodeLetter('z', true, enabled);
  QCOMPARE(returnTypingDecodeLetter(unshifted, false, enabled), KeyID('a'));
  QCOMPARE(returnTypingDecodeLetter(unshifted, true, enabled), KeyID('A'));
  QCOMPARE(returnTypingDecodeLetter(shifted, false, enabled), KeyID('Z'));
  QCOMPARE(returnTypingDecodeLetter(shifted, true, enabled), KeyID('z'));
  QCOMPARE(returnTypingEncodeLetter('A', false, kReturnTypingText), KeyID('A'));
  QCOMPARE(returnTypingEncodeLetter('1', false, enabled), KeyID('1'));
  QVERIFY(returnTypingCodeOffered(shifted, enabled));
  QVERIFY(!returnTypingCodeOffered(shifted, kReturnTypingText));
  QVERIFY(!returnTypingCodeOffered(kReturnTypingLetterCodeBase + 52, enabled));
}

QTEST_MAIN(ServerTests)
