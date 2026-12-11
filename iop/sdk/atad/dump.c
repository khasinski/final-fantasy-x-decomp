/* ATAD.IRX - prints an ATA identify string (byte-swapped pairs); not referenced. */
extern int putchar(int); /* stdio 6 */

void ata_dump_string(unsigned short *str, int len)
{
    char *s = (char *)str;

    while (len) {
        putchar(s[1]);
        len -= 2;
        putchar(s[0]);
        s += 2;
    }
    putchar('\n');
}
