# CF 1332C — K-Complete Word

## My original reasoning

> The thing that I thought was that if it's like K complete and if it's like palindrome, it means each K segment must be palindrome. So what I did was like, if for example in the first segment, first and last if they are same right, in the second segment first and last should be also the same. Even in this third one and so on. So like I want to minimize the number of edits, right? So essentially if it's a character, let's say it was B, occur the highest number of times. Then I need to perform like it's, I mean it's best to convert all the other ones into B, right? Similarly I extended the idea to the second one and the last but first one in the first segment. And in the second segment and so on

## Summary of my reasoning

Since the string is K-periodic and a palindrome, every
aligned K-length block must itself be a palindrome, and
all these blocks must be identical.

Consider the first and last characters of every block.
All of them must eventually become the same character.

To minimize modifications, choose the character occurring
most frequently among these positions and replace every
other character with it.

Extend this observation to the second and second-last
characters, and continue inward.

For odd K, count the middle position of each block only once.

## Equivalence classes

Periodicity requires positions `i` and `i+k` to match whenever both exist. By transitivity, all positions with the same residue modulo `k` must match.

The palindrome condition requires positions `i` and `n-1-i` to match. Since `n` is a multiple of `k`, reflecting a position with residue `j` gives residue `k-1-j`. Reflecting again returns to `j`. Each class therefore consists of these two residues, or just one residue when they coincide at the middle of an odd-length block.

If a class becomes a single letter, its replacement cost is the class size minus that letter's frequency. Keep a letter with maximum frequency to minimize the cost. The classes are disjoint and independent, so add their minimum costs.

## Post-AC learning

The equality constraints can also be represented as edges between positions. A disjoint-set union (DSU) can find the connected components by joining positions linked by periodicity or reflection. The mirrored residues give those components directly, which lets the accepted solution count each class using one array of 26 frequencies.
