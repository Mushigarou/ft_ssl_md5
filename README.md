## Chunks shuffling
- A, B, C, D (intialized with intial state)
- B --> C
- C --> D
- D --> A
- A ---> *combine function* --> B

## Funtions to use in each round

- *i < 16* _ `F(B, C, D) = (B & C) | (~B & D)`
- *i < 32* _ `G(B, C, D) = (B & D) | (C & ~D)`
- *i < 48* _ `H(B, C, D) = B ^ C ^ D`
- *i < 64* _ `I(B, C, D) = C ^ (B | ~D)`

- K and R are constants.

`combine = rotate((G(B,C,D,i) + A + input[i] + k[i]), r[i]) + B`


