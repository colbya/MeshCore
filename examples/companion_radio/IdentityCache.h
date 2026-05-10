#pragma once

#include <Arduino.h>
#include <Identity.h>

/**
 * \brief  RAM-resident multi-identity slot manager (per-key send extension).
 *
 * Slot 0 is reserved for the device's flash identity (loaded automatically
 * from Mesh::self_id at construction). Slots 1..3 are host-managed: the
 * companion app loads keypairs into them via the LOAD_KEY_SLOT command,
 * and subsequent SEND_MSG_WITH_KEY / SEND_ADVERT_WITH_KEY commands sign
 * and encrypt under those slots without touching flash.
 *
 * On reboot all host slots are cleared — RAM only, no flash wear.
 */
class IdentityCache {
public:
  static constexpr uint8_t kSlotCount = 4;
  static constexpr uint8_t kHostSlotMin = 1;
  static constexpr uint8_t kHostSlotMax = kSlotCount - 1;

  IdentityCache();

  /**
   * \brief  Initialize slot 0 from the device's flash identity. Must be
   * called once during MyMesh::begin after self_id is loaded from flash.
   */
  void bindDeviceIdentity(const mesh::LocalIdentity& self_id);

  /**
   * \brief  Load a 64-byte private key into a host slot (1..3). Returns
   * true on success, false on out-of-range slot or invalid key.
   *
   * Slot 0 cannot be overwritten — it tracks the device's flash identity
   * and is updated only via CMD_IMPORT_PRIVATE_KEY.
   */
  bool loadHostSlot(uint8_t slot_idx, const uint8_t prv[64]);

  /**
   * \brief  Read-only access to a slot's identity. Returns nullptr if
   * the slot is unloaded (host slots default to unloaded after boot).
   */
  const mesh::LocalIdentity* slot(uint8_t slot_idx) const;

  /**
   * \brief  Drop a host slot's keypair. Slot 0 is never cleared by this.
   */
  void clearHostSlot(uint8_t slot_idx);

  /**
   * \brief  Drop all host slots (slots 1..3). Called on reboot via
   * cold start, and explicitly when the operator wants to invalidate
   * all loaded identities.
   */
  void clearHostSlots();

  bool isSlotLoaded(uint8_t slot_idx) const;

private:
  mesh::LocalIdentity _slots[kSlotCount];
  bool _loaded[kSlotCount];
};
