// Fuzzes the deserialisers of the FHE messages parties exchange in the HE-based offline phases
// (hemi/temi/soho/cowgear/chaigear key exchange, ciphertexts and zero-knowledge proofs):
// FHE_Params, FHE_PK, Ciphertext, Rq_Element, Plaintext, AddableVector and Proof::Preimages.
// Byte 0 picks the decoder, the rest is the message.
//
// Kept across inputs on purpose: the FHE_Params and public key generated once in
// LLVMFuzzerInitialize. The decoders only read them (const pointers/references), and every
// input unpacks into freshly constructed objects.
#include "FHE/FHE_Params.h"
#include "FHE/FHE_Keys.h"
#include "FHE/Ciphertext.h"
#include "FHE/Plaintext.h"
#include "FHE/Rq_Element.h"
#include "FHE/AddableVector.h"
#include "FHEOffline/Proof.h"
#include "Tools/octetStream.h"

#include <cstdint>
#include <exception>

static FHE_Params* params;
static FHE_PK* pk;

extern "C" int LLVMFuzzerInitialize(int*, char***)
{
    // as Utils/he-example.cpp: no multiplications, 32-bit plaintext prime
    params = new FHE_Params(0, 0);
    params->basic_generation_mod_prime(32);
    pk = new FHE_PK(*params);
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    if (size < 1)
        return -1;
    int mode = data[0] % 8;
    octetStream os(size - 1, data + 1);
    try
    {
        switch (mode)
        {
        case 0:
        {
            FHE_Params p;
            p.unpack(os);
            break;
        }
        case 1:
        {
            FHE_PK k(*params);
            k.unpack(os);
            break;
        }
        case 2:
        {
            Ciphertext c(*params);
            c.unpack(os);
            break;
        }
        case 3:
        {
            Rq_Element r(*params);
            r.unpack(os, *params);
            break;
        }
        case 4:
        {
            Plaintext_mod_prime m(*params);
            m.unpack(os);
            break;
        }
        case 5:
        {
            AddableVector<Ciphertext> v;
            v.unpack(os, Ciphertext(*params));
            break;
        }
        case 6:
        {
            Proof::Preimages pre(1, *pk, params->get_plaintext_modulus(), 2);
            pre.unpack(os);
            break;
        }
        case 7:
        {
            FHE_SK s(*params);
            s.unpack(os);
            break;
        }
        }
    }
    catch (std::exception&)
    {
        return -1;
    }
    return 0;
}
