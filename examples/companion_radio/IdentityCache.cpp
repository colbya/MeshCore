#include "IdentityCache.h"

IdentityCache::IdentityCache() {
  for (uint8_t i = 0; i < kSlotCount; i++) {
    _loaded[i] = false;
  }
}

void IdentityCache::bindDeviceIdentity(const mesh::LocalIdentity& self_id) {
  _slots[0] = self_id;
  _loaded[0] = true;
}

bool IdentityCache::loadHostSlot(uint8_t slot_idx, const uint8_t prv[64]) {
  if (slot_idx < kHostSlotMin || slot_idx > kHostSlotMax) return false;
  if (!mesh::LocalIdentity::validatePrivateKey(prv)) return false;

  _slots[slot_idx].readFrom(prv, 64);
  _loaded[slot_idx] = true;
  return true;
}

const mesh::LocalIdentity* IdentityCache::slot(uint8_t slot_idx) const {
  if (slot_idx >= kSlotCount) return nullptr;
  return _loaded[slot_idx] ? &_slots[slot_idx] : nullptr;
}

void IdentityCache::clearHostSlot(uint8_t slot_idx) {
  if (slot_idx < kHostSlotMin || slot_idx > kHostSlotMax) return;
  _loaded[slot_idx] = false;
  // No need to zero the bytes — the slot is treated as unloaded; if it's
  // ever re-loaded, readFrom() overwrites the buffer in full.
}

void IdentityCache::clearHostSlots() {
  for (uint8_t i = kHostSlotMin; i <= kHostSlotMax; i++) {
    _loaded[i] = false;
  }
}

bool IdentityCache::isSlotLoaded(uint8_t slot_idx) const {
  if (slot_idx >= kSlotCount) return false;
  return _loaded[slot_idx];
}
