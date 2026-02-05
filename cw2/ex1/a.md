### Exercise 1

**a) Compare Figure 5-17 with Figure 5-18. The change from 4-level mapping to 5-level mapping increases the maximum size of virtual address spaces. Calculate the maximum size for each case.**

----

**4-level mapping**

2^48 = 256TB


**5-level mapping**

2^57 = 128PB


The highest used bit determines how many distinct virtual addresses the processor can generate and translate, with 48 used bits on 4-level mapping there are 2⁴⁸ possible addresses (256 TB); with 57 used bits on 5-level mapping there are 2⁵⁷ (128 PB).