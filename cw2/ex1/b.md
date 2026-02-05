### Exercise 1

**b) Subsections 1.1.3 and 5.3.1 specify a canonical address form for virtual addresses. With 4-level mapping, canonical addresses go from 0x0000000000000000 to 0x________________ and then from 0x________________ to 0xFFFFFFFFFFFFFFFF. Complete the missing values and write the canonical ranges for 5-level mapping.**

----

**4-level mapping**

Bits 63:48 are a sign extension of bit 47.
If bit 47 is 0 → upper bits (63:48) must be all 0.
If bit 47 is 1 → upper bits (63:48) must be all 1.
So 

0x0000_0000_0000_0000 to 0x0000_7FFF_FFFF_FFFF
and
0xFFFF_8000_0000_0000 to 0xFFFF_FFFF_FFFF_FFFF


**5-level mapping**

Bits 63:57 are a sign extension of bit 56.
If bit 56 is 0 → upper bits (63:57) must be all 0.
If bit 56 is 1 → upper bits (63:57) must be all 1.
So 

0x0000_0000_0000_0000 to 0x007FF_FFFF_FFFF_FFF
and
0xFF80_0000_0000_0000 to 0xFF80_0000_0000_0000
