/*
 * colors.h
 * ANSI escape codes for terminal colors and styling.
 */

#ifndef COLORS_H
#define COLORS_H

/* ---- Reset / Style ---- */
#define RST    "\033[0m"
#define BOLD   "\033[1m"
#define DIM    "\033[2m"
#define ULINE  "\033[4m"

/* ---- Foreground (regular) ---- */
#define FG_RED "\033[31m"
#define FG_GRN "\033[32m"
#define FG_YEL "\033[33m"
#define FG_BLU "\033[34m"
#define FG_MAG "\033[35m"
#define FG_CYN "\033[36m"
#define FG_WHT "\033[37m"

/* ---- Foreground (bright) ---- */
#define FG_BRED "\033[91m"
#define FG_BGRN "\033[92m"
#define FG_BYEL "\033[93m"
#define FG_BBLU "\033[94m"
#define FG_BMAG "\033[95m"
#define FG_BCYN "\033[96m"
#define FG_BWHT "\033[97m"

/* ---- PID colour helper ---- */
static inline const char *get_pid_color(int pid)
{
    static const char *colors[] = {
        "\033[96m",   /* bright cyan    */
        "\033[93m",   /* bright yellow  */
        "\033[92m",   /* bright green   */
        "\033[95m",   /* bright magenta */
        "\033[91m",   /* bright red     */
        "\033[94m",   /* bright blue    */
    };
    if (pid <= 0) return "\033[2m";            /* dim for IDLE */
    return colors[(pid - 1) % 6];
}

#endif /* COLORS_H */
