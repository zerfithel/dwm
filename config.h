/* See LICENSE file for copyright and license details. */

/* appearance */
#define NORMFG     ("#bbbbbb")
#define NORMBG     ("#222222")
#define NORMBORDER ("#444444")
#define SELFG      ("#eeeeee")
#define SELBG      ("#005577")
#define SELBORDER  ("#005577")

static unsigned int borderpx  = 1;        /* border pixel of windows */
static unsigned int gappx     = 6;        /* gaps between windows */
static unsigned int snap      = 32;       /* snap pixel */
static int showbar            = 1;        /* 0 means no bar */
static int topbar             = 1;        /* 0 means bottom bar */
static const char *fonts[]    = { "monospace:size=10" };
static char dmenufont[]       = "monospace:size=10";
static const char *colors[][3]      = {
	/*               fg      bg      border   */
	[SchemeNorm] = { NORMFG, NORMBG, NORMBORDER },
	[SchemeSel]  = { SELFG,  SELBG,  SELBORDER },
};

/* tagging */
static const char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class      instance    title       tags mask     isfloating   isfullscreen   monitor */
	{ NULL,       NULL,       NULL,       0,            0,           0,             -1 },
};

/* layout(s) */
static float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static int nmaster     = 1;    /* number of clients in master area */
static int resizehints = 1;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },    /* first entry is default */
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "[M]",      monocle },
	{ "||",       equal },
};

/* key definitions */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static char dmenumon[8]; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "dmenu_run", "-m", dmenumon, "-fn", dmenufont, "-nb", NORMBG, "-nf", NORMFG, "-sb", SELBG, "-sf", SELFG, NULL };
static const char *termcmd[]  = { "st", NULL };
static const char *scrshotcmd[] = { "/bin/sh", "-c", "\"$HOME/.dwm/scripts/screenshot.sh\"", NULL };

#include "movestack.c"
static const Key keys[] = {
	/* modifier                     key            function        argument */
	{ MODKEY,                       XK_Print,      spawn,          {.v = scrshotcmd } },
	{ MODKEY,                       XK_r,          spawn,          {.v = dmenucmd } },
	{ MODKEY|ShiftMask,             XK_Return,     spawn,          {.v = termcmd } },
	{ MODKEY,                       XK_b,          togglebar,      {0} },
	{ MODKEY,                       XK_j,          focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_k,          focusstack,     {.i = -1 } },
	{ MODKEY,                       Button3,       resizemouse,    {0} },
	{ MODKEY,                       XK_i,          incnmaster,     {.i = +1 } },
	{ MODKEY,                       XK_d,          incnmaster,     {.i = -1 } },
	{ MODKEY,                       XK_h,          setmfact,       {.f = -0.05} },
	{ MODKEY,                       XK_l,          setmfact,       {.f = +0.05} },
	{ MODKEY|ShiftMask,             XK_j,          movestack,      {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_k,          movestack,      {.i = -1 } },
	{ MODKEY,                       XK_Return,     zoom,           {0} },
	{ MODKEY,                       XK_Tab,        view,           {0} },
	{ MODKEY|ShiftMask,             XK_q,          killclient,     {0} },
	{ MODKEY,                       XK_t,          setlayout,      {.v = &layouts[0]} },
	{ MODKEY,                       XK_f,          setlayout,      {.v = &layouts[1]} },
	{ MODKEY,                       XK_m,          setlayout,      {.v = &layouts[2]} },
	{ MODKEY,                       XK_e,          setlayout,      {.v = &layouts[3]} },
	{ MODKEY,                       XK_space,      setlayout,      {0} },
	{ MODKEY|ShiftMask,             XK_space,      togglefloating, {0} },
	{ MODKEY,                       XK_y,          togglefullscr,  {0} },
	{ MODKEY,                       XK_Down,       moveresize,     {.v = "0x 25y 0w 0h" } },
	{ MODKEY,                       XK_Up,         moveresize,     {.v = "0x -25y 0w 0h" } },
	{ MODKEY,                       XK_Right,      moveresize,     {.v = "25x 0y 0w 0h" } },
	{ MODKEY,                       XK_Left,       moveresize,     {.v = "-25x 0y 0w 0h" } },
	{ MODKEY|ShiftMask,             XK_Down,       moveresize,     {.v = "0x 0y 0w 25h" } },
	{ MODKEY|ShiftMask,             XK_Up,         moveresize,     {.v = "0x 0y 0w -25h" } },
	{ MODKEY|ShiftMask,             XK_Right,      moveresize,     {.v = "0x 0y 25w 0h" } },
	{ MODKEY|ShiftMask,             XK_Left,       moveresize,     {.v = "0x 0y -25w 0h" } },
	{ MODKEY|ControlMask,           XK_Up,         moveresizeedge, {.v = "t"} },
	{ MODKEY|ControlMask,           XK_Down,       moveresizeedge, {.v = "b"} },
	{ MODKEY|ControlMask,           XK_Left,       moveresizeedge, {.v = "l"} },
	{ MODKEY|ControlMask,           XK_Right,      moveresizeedge, {.v = "r"} },
	{ MODKEY|ControlMask|ShiftMask, XK_Up,         moveresizeedge, {.v = "T"} },
	{ MODKEY|ControlMask|ShiftMask, XK_Down,       moveresizeedge, {.v = "B"} },
	{ MODKEY|ControlMask|ShiftMask, XK_Left,       moveresizeedge, {.v = "L"} },
	{ MODKEY|ControlMask|ShiftMask, XK_Right,      moveresizeedge, {.v = "R"} },
	{ MODKEY,                       XK_0,          view,           {.ui = ~0 } },
	{ MODKEY|ShiftMask,             XK_0,          tag,            {.ui = ~0 } },
	{ MODKEY,                       XK_comma,      focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period,     focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,      tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period,     tagmon,         {.i = +1 } },
	{ MODKEY,                       XK_Escape,     xresreload,     {0} },
	TAGKEYS(                        XK_1,                          0)
	TAGKEYS(                        XK_2,                          1)
	TAGKEYS(                        XK_3,                          2)
	TAGKEYS(                        XK_4,                          3)
	TAGKEYS(                        XK_5,                          4)
	TAGKEYS(                        XK_6,                          5)
	TAGKEYS(                        XK_7,                          6)
	TAGKEYS(                        XK_8,                          7)
	TAGKEYS(                        XK_9,                          8)
	{ MODKEY|ShiftMask,             XK_e,          quit,           {0} },
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};

/* X resources to update */
static const XResPref resources[] = {
	/* name                type     address */
	{ "dwm.font",          STRING,  &fonts[0] },
	{ "dwm.font",          STRING,  &dmenucmd[4] },
	{ "dwm.background",    STRING,  &dmenucmd[6] },
	{ "dwm.foreground",    STRING,  &dmenucmd[8] },
	{ "dwm.backgroundSel", STRING,  &dmenucmd[10] },
	{ "dwm.foregroundSel", STRING,  &dmenucmd[12] },
	{ "dwm.foreground",    STRING,  &colors[SchemeNorm][ColFg] },
	{ "dwm.background",    STRING,  &colors[SchemeNorm][ColBg] },
	{ "dwm.border",        STRING,  &colors[SchemeNorm][ColBorder] },
	{ "dwm.foregroundSel", STRING,  &colors[SchemeSel][ColFg] },
	{ "dwm.backgroundSel", STRING,  &colors[SchemeSel][ColBg] },
	{ "dwm.borderSel",     STRING,  &colors[SchemeSel][ColBorder] },
	{ "dwm.borderpx",      INTEGER, &borderpx },
	{ "dwm.gappx",         INTEGER, &gappx },
	{ "dwm.snap",          INTEGER, &snap },
	{ "dwm.showbar",       INTEGER, &showbar },
	{ "dwm.topbar",        INTEGER, &topbar },
	{ "dwm.nmaster",       INTEGER, &nmaster },
	{ "dwm.resizehints",   INTEGER, &resizehints },
	{ "dwm.mfact",         FLOAT,   &mfact },
};
