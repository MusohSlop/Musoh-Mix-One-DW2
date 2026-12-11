# Display and text

- KanjiLoadUV now declares the 1,252-entry font code table, the 288-byte packed glyph cells, the third 32-byte texture descriptor and the 96-byte GS image packet. The original table is strictly ascending and its endpoint loads agree with exact PutKanji. The endpoint check keeps the original search's initial upper bound of 1,252 from accessing beyond the table.
- Eight builds including baseline and final source. Direct verification returns MISMATCH at 444/444 bytes with 12 relocations and unchanged score 32. Passing the table into the helper, naming the narrowed coordinates, and returning the glyph pointer from the helper all scored worse. The remaining differences are register allocation and the resulting prologue order.
