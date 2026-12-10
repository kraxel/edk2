/** @file
  Cryptographic Library Information Implementation.

  This module provides version information for the underlying OpenSSL library.

  Copyright (c) Microsoft Corporation.
  SPDX-License-Identifier: BSD-2-Clause-Patent

**/

#include <Library/BaseLib.h>
#include <Guid/CryptoOpId.h>

#include "InternalCryptLib.h"

#include <openssl/opensslv.h>
#include <openssl/crypto.h>

//
// Dispatch GetCryptoOpCapability() requests to operation-specific handlers.
//

#define WITH_PQC 0

STATIC CHAR8  mRsaSha256[] = "1.2.840.113549.1.1.11";
STATIC CHAR8  mRsaSha384[] = "1.2.840.113549.1.1.12";
STATIC CHAR8  mRsaSha512[] = "1.2.840.113549.1.1.13";
#if WITH_PQC
STATIC CHAR8  mMlDsa87[] = "2.16.840.1.101.3.4.3.19";
#endif

STATIC BASE_CRYPT_OP_CAPABILITY  mVerifyCaps[] = {
  { mRsaSha256, sizeof (mRsaSha256) },
  { mRsaSha384, sizeof (mRsaSha384) },
  { mRsaSha512, sizeof (mRsaSha512) },
#if WITH_PQC
  { mMlDsa87, sizeof (mMlDsa87) },
#endif
};

STATIC CHAR8  mSha256[] = "2.16.840.1.101.3.4.2.1";
STATIC CHAR8  mSha384[] = "2.16.840.1.101.3.4.2.2";
STATIC CHAR8  mSha512[] = "2.16.840.1.101.3.4.2.3";

STATIC BASE_CRYPT_OP_CAPABILITY  mDigestCaps[] = {
  { mSha256, sizeof (mSha256) },
  { mSha384, sizeof (mSha384) },
  { mSha512, sizeof (mSha512) },
};

typedef struct {
  EFI_GUID                    *OpId;
  BASE_CRYPT_OP_CAPABILITY    *Capabilities;
  UINTN                       CapabilityCount;
} CRYPTO_CAPS;

STATIC CRYPTO_CAPS  mCryptoCaps[] = {
  { &gCryptoOpCmsVerifyGuid,          mVerifyCaps, ARRAY_SIZE (mVerifyCaps) },
  { &gCryptoOpCmsContentDigestGuid,   mDigestCaps, ARRAY_SIZE (mDigestCaps) },
  { &gCryptoOpAuthenticodeVerifyGuid, mVerifyCaps, ARRAY_SIZE (mVerifyCaps) },
  { &gCryptoOpAuthenticodeHashGuid,   mDigestCaps, ARRAY_SIZE (mDigestCaps) },
};

/**
  Returns the supported algorithm OIDs for a crypto operation.

  @param[in]  OpIdGuid        GUID identifying the crypto operation.
  @param[out] Capabilities    Allocated array of supported algorithms.
  @param[out] CapabilityCount Number of elements in Capabilities.

  @retval EFI_SUCCESS            The capability array was returned.
  @retval EFI_NOT_FOUND          OpIdGuid is not supported.
  @retval EFI_OUT_OF_RESOURCES   The capability array could not be allocated.
  @retval EFI_INVALID_PARAMETER  An argument is NULL.
**/
EFI_STATUS
EFIAPI
GetCryptoOpCapability (
  IN  CONST EFI_GUID            *OpIdGuid,
  OUT BASE_CRYPT_OP_CAPABILITY  **Capabilities,
  OUT UINTN                     *CapabilityCount
  )
{
  UINTN  Index;
  UINTN  Size;

  if (Capabilities != NULL) {
    *Capabilities = NULL;
  }

  if (CapabilityCount != NULL) {
    *CapabilityCount = 0;
  }

  if ((OpIdGuid == NULL) || (Capabilities == NULL) || (CapabilityCount == NULL)) {
    return EFI_INVALID_PARAMETER;
  }

  for (Index = 0; Index < ARRAY_SIZE (mCryptoCaps); Index++) {
    if (CompareGuid (OpIdGuid, mCryptoCaps[Index].OpId)) {
      Size             = sizeof (BASE_CRYPT_OP_CAPABILITY) * mCryptoCaps[Index].CapabilityCount;
      *Capabilities    = AllocatePool (Size);
      *CapabilityCount = mCryptoCaps[Index].CapabilityCount;
      CopyMem (*Capabilities, mCryptoCaps[Index].Capabilities, Size);
      return EFI_SUCCESS;
    }
  }

  return EFI_NOT_FOUND;
}
