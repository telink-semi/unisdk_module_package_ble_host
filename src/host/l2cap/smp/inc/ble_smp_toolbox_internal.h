/********************************************************************************************************
 * @file    ble_smp_toolbox_internal.h
 *
 * @brief   This is the header file for TLSR/TL
 *
 * @author  Bluetooth Group
 * @date    2024
 *
 * @par     Copyright (c) 2024, Telink Semiconductor (Shanghai) Co., Ltd.
 *          All rights reserved.
 *
 *          The information contained herein is confidential property of Telink
 *          Semiconductor (Shanghai) Co., Ltd. and is available under the terms
 *          of Commercial License Agreement between Telink Semiconductor (Shanghai)
 *          Co., Ltd. and the licensee or the terms described here-in. This heading
 *          MUST NOT be removed from this file.
 *
 *          Licensee shall not delete, modify or alter (or permit any third party to delete, modify, or
 *          alter) any information contained herein in whole or in part except as expressly authorized
 *          by Telink semiconductor (shanghai) Co., Ltd. Otherwise, licensee shall be solely responsible
 *          for any claim to the extent arising out of or relating to such deletion(s), modification(s)
 *          or alteration(s).
 *
 *          Licensees are granted free, non-transferable use of the information in this
 *          file under Mutual Non-Disclosure Agreement. NO WARRANTY of ANY KIND is provided.
 *
 *******************************************************************************************************/

struct func_c1_param {
    const uint8_t *k;      /** < k is 128 bits */
    const uint8_t *r;      /** < r is 128 bits */
    const uint8_t *preq;   /** < preq is 56 bits */
    const uint8_t *pres;   /** < pres is 56 bits */
    uint8_t iat;        /** < iat is 1 bit */
    const uint8_t *ia;     /** < ia is 48 bits */
    uint8_t rat;        /** < rat is 1 bit */
    const uint8_t *ra;     /** < ra is 48 bits */
};

struct func_s1_param {
    const uint8_t *k;       /** < k is 128 bits */
    const uint8_t *r1;      /** < r1 is 128 bits */
    const uint8_t *r2;      /** < r2 is 128 bits */
};

struct func_f4_param {
    const uint8_t *U;      /** < U is 256 bits */
    const uint8_t *V;      /** < V is 256 bits */
    const uint8_t *X;      /** < X is 128 bits */
    uint8_t Z;             /** < Y is 8 bits */
};

struct func_f5_param {
    const uint8_t *W;      /** < W is 256 bits */
    const uint8_t *N1;     /** < N1 is 128 bits */
    const uint8_t *N2;     /** < N2 is 128 bits */
    const uint8_t *A1;     /** < A1 is 56 bits */
    const uint8_t *A2;     /** < A2 is 56 bits */
};

struct func_f6_param {
    const uint8_t *W;      /** < W is 128 bits */
    const uint8_t *N1;     /** < N1 is 128 bits */
    const uint8_t *N2;     /** < N2 is 128 bits */
    const uint8_t *R;      /** < R is 128 bits */
    uint32_t io_cap;       /** < io_cap is 24 bits */
    const uint8_t *A1;     /** < A1 is 56 bits */
    const uint8_t *A2;     /** < A2 is 56 bits */
};

struct func_g2_param {
    const uint8_t *U;      /** < U is 256 bits */
    const uint8_t *V;      /** < V is 256 bits */
    const uint8_t *X;      /** < X is 128 bits */
    const uint8_t *Y;      /** < Y is 128 bits */
};

struct func_h6_param {
    const uint8_t *W;      /** < W is 128 bits */
    const char *key_id;    /** < keyID is 32 bits, always string, "tmp1", "tmp2", "lebr", "brle" */
};

struct func_h7_param {
    const uint8_t *salt;   /** < salt is 128 bits */
    const uint8_t *W;      /** < W is 128 bits */
};

/**
 *   @brief SMP Toolbox Function ah for random address hash.
 *
 *   @param[in] key Key for the hash function, IRK.
 *   @param[in] r Random number, only 24bits are used.
 *
 *   @return The hash value.
 *
 *   @note ah(k, r) = e(k, r’) mod 2^24, r’ = r || padding.
 */
uint32_t ble_host_smp_toolbox_func_ah(const uint8_t key[16], uint32_t r);

/**
 *   @brief SMP Toolbox Function c1 for confirm value generation(LE legacy pairing).
 *
 *   @param[in] param Pointer to the input parameters.
 *   @param[out] c1_res Pointer to the output confirm value.
 *
 *   @note c1(k, r, preq, pres, iat, rat, ia, ra) = e(k, e(k, r XOR p1) XOR p2)
 *   p1 = pres || preq || rat || iat
 *   p2 = padding || ia || ra
 *
 *   c1 function is used legacy pairing generations confirm value.
 *   Confirm value = c1(TK, Random, pairing request, pairing response,
 *                      initiating device address type, initiating device address,
 *                      responding device address type, responding device address)
 */
void ble_host_smp_toolbox_func_c1(const struct func_c1_param *param, uint8_t c1_res[16]);

/**
 *   @brief SMP Toolbox Function s1 for key generation(LE legacy pairing).
 *
 *   @param[in] param Pointer to the input parameters.
 *   @param[out] s1_res Pointer to the output key.
 *
 *   @note s1(k, r1, r2) = e(k, r’)
 *   r’ = r1’ || r2’
 *   r1’ = r1 mod 2^64
 *   r2’ = r2 mod 2^64
 *
 *   s1 function is used legacy pairing generations STK.
 *   STK = s1(TK, Random R, Random I)
 */
void ble_host_smp_toolbox_func_s1(const struct func_s1_param *param, uint8_t s1_res[16]);

/**
 *   @brief SMP Toolbox Function f4 for LE secure connections confirm value generation.
 *
 *   @param[in] param Pointer to the input parameters.
 *   @param[out] f4_res Pointer to the output confirm value.
 *
 *   @note f4(U, V, X, Z) = ASE-CMACx(U || V || Z)
 *     Just Works/Numeric Comparison: Ca = f4(PKax, PKbx, Na, 0)   cb = f4(PKbx, PKax, Nb, 0)
 *     Out-of-Band: Ca = f4(PKax, PKbx, ra, 0)   cb = f4(PKbx, PKax, rb, 0)
 *     Passkey Entry: Cai = f4(PKax, PKbx, Nai, rai)   cb = f4(PKbx, PKax, Nbi, rbi)
 */
void ble_host_smp_toolbox_func_f4(const struct func_f4_param *param, uint8_t f4_res[16]);

/**
 *   @brief SMP Toolbox Function f5 for LE secure connections key generation.
 *
 *   @param[in] param Pointer to the input parameters.
 *   @param[out] f5_res_mac Pointer to the output MAC key.
 *   @param[out] f5_res_ltk Pointer to the output LTK.
 *
 *   @note f5(W, N1, N2, A1, A2) = ASE-CMACt(Counter = 0 || KeyID || N1 || N2 || A1 || A2 || Length = 256) || AES-CMACt(Counter = 1 || KeyID || N1 || N2 || A1 || A2 || Length = 256)
 *     KeyID is string "btle", ASCII as 0x62746c65.
 *     The key(T) is computed: T = ASE-CMACsalt(W)
 *        salt is value 6C888391_AAF5A538_60370BDB_5A6083BE
 *     MacKey || LTK = f5(DHKey, Nc, Np, BD_ADDR_C, BD_ADDR_P).
 */
void ble_host_smp_toolbox_func_f5(const struct func_f5_param *param, uint8_t f5_res_mac[16], uint8_t f5_res_ltk[16]);

/**
 *   @brief SMP Toolbox Function f6 for LE secure connections check value generation.
 *
 *   @param[in] param Pointer to the input parameters.
 *   @param[out] f6_res Pointer to the output check value.
 *
 *   @note f6(W, N1, N2, R, io_cap, A1, A2) = ASE-CMACw(N1 || N2 || R || io_cap || A1 || A2)
 *     Just Works/Numeric Comparison: Ea = f6(MacKey, Na, Nb, 0, io_capA, A, B)  Eb = f6(MacKey, Nb, Na, 0, io_capB, B, A)
 *     Out-of-Band: Ea = f6(MacKey, Na, Nb, 0, io_capA, A, B)  Eb = f6(MacKey, Nb, Na, 0, io_capB, B, A)
 *     Passkey Entry: Eai = f6(MacKey, Na20, Nb20, rb, io_capA, A, B)  Ebi = f6(MacKey, Nb20, Na20, ra, io_capB, B, A)
 */
void ble_host_smp_toolbox_func_f6(const struct func_f6_param *param, uint8_t f6_res[16]);

/**
 *   @brief SMP Toolbox Function g2 for LE secure connections numeric comparison value generation.
 *
 *   @param[in] param Pointer to the input parameters.
 *
 *   @return g2_res Pointer to the output numeric comparison value.
 *
 *   @note g2(U, V, X, Y) = AES-CMACx(U || V || Y) mod 2^32 mod 10^6
 */
uint32_t ble_host_smp_toolbox_func_g2(const struct func_g2_param *param);

/**
 *   @brief SMP Toolbox Function h6 for Link key conversion.
 *
 *   @param[in] param Pointer to the input parameters.
 *   @param[out] h6_res Pointer to the output link key.
 *
 *   @note h6(W, keyID) = AES-CMACw(keyID)
 */
void ble_host_smp_toolbox_func_h6(const struct func_h6_param *param, uint8_t h6_res[16]);

/**
 *   @brief SMP Toolbox Function h7 for Link key conversion.
 *
 *   @param[in] param Pointer to the input parameters.
 *   @param[out] h7_res Pointer to the output link key.
 *
 *   @note h7(salt, W) = AES-CMACsalt(W)
 */
void ble_host_smp_toolbox_func_h7(const struct func_h7_param *param, uint8_t h7_res[16]);

/**
 *   @brief SMP toolbox generate LTK when LE legacy pairing.
 *
 *   @param[out] ltk Pointer to the output LTK.
 *   @param[out] ediv Pointer to the output EDIV.
 *   @param[out] random Pointer to the output random number.
 *
 *   @note The LTK is generated using the SMP Toolbox function s1 and the input parameters.
 */
void ble_host_smp_toolbox_generate_ltk(uint8_t ltk[16], uint16_t *ediv, uint64_t *random);

/**
 *   @brief SMP toolbox check LTK when LE legacy pairing.
 *
 *   @param[in] ltk Pointer to the input LTK.
 *   @param[in] ediv EDIV value.
 *   @param[in] random Random number.
 *
 *   @return True if the LTK is valid, False otherwise.
 */
bool ble_host_smp_toolbox_check_ltk(const uint8_t ltk[16], uint16_t ediv, uint64_t random);
