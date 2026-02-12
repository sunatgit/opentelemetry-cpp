// Copyright The OpenTelemetry Authors
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <mutex>

#include "opentelemetry/version.h"

OPENTELEMETRY_BEGIN_NAMESPACE
namespace common
{

/**
 * A Mutex wrapper that delegates to std::mutex.
 *
 * std::mutex provides the best platform-native behavior:
 * - On Linux: uses futex with adaptive spinning
 * - On Windows (MSVC): uses SRWLock internally
 * - On macOS: uses os_unfair_lock or pthread_mutex
 *
 * This replaces the previous custom spin-lock implementation which suffered
 * from contention issues due to its sleep_for(1ms) back-off strategy.
 *
 * This class implements the `BasicLockable` specification:
 * https://en.cppreference.com/w/cpp/named_req/BasicLockable
 */
class SpinLockMutex
{
public:
  SpinLockMutex() noexcept {}
  ~SpinLockMutex() noexcept                       = default;
  SpinLockMutex(const SpinLockMutex &)            = delete;
  SpinLockMutex &operator=(const SpinLockMutex &) = delete;

  /** Attempts to lock the mutex. Returns immediately with `true` (success) or `false` (failure). */
  bool try_lock() noexcept { return mutex_.try_lock(); }

  /** Blocks until a lock can be obtained for the current thread. */
  void lock() noexcept { mutex_.lock(); }

  /** Releases the lock held by the execution agent. Throws no exceptions. */
  void unlock() noexcept { mutex_.unlock(); }

private:
  std::mutex mutex_;
};

}  // namespace common
OPENTELEMETRY_END_NAMESPACE
