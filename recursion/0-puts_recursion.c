#include "main.h"
/*The standard library provides a similar function: puts. Run man puts to learn more.
 * Prototype: void _puts_recursion(char *s);
 */
void _puts_recursion(char *s)
{
    if (*s == '\0')
    {
        _putchar('\n');
        return;
    }
    _putchar(*s);
    _puts_recursion(s + 1);
}
