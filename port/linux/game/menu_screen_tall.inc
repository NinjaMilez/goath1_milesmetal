/*
MENU_SCREEN_TALL.INC

A hand-written screen of the tall layout (docs/menu_screens.md): one with a
<table>, laid out as Settings' and the browsers' screens are, the screen's
whole height (tools/port_settings.py's BROWSER_TALL): its <header>'s title in
the band at the top (its detail at the band's right, its button in it), its
<tabs> under the band, the <table> under them at the left (its columns'
titles, the line, its rows; its words for no rows, and its button, in their
place) and its <panel> beside it at the right, a <search> of its own at the
top's right, and the <buttons> at the foot. On a touchscreen, its touch
layout: the tabs chips, a row two lines of its cells (each column's touch
place), no columns' titles (a <search> of the screen's at the top's right,
SORT naming the sort), the buttons a touchscreen's.

Each block's widgets are made once, as the screen is made (menu_screen.c's
screen_build), their places, widths and pictures kept here (screen_box): each
frame they are moved and made wider on a wide screen (16:9's layout: each
box's "dx dw", and past 16:9 the tall layout's past), and the table's rows,
the panel's lines and the rest are shown from the bindings and the table's
row source. Included by menu_screen.c.
*/

/* ---------- the layout, in the menus' 640 by 480 units (tools/port_settings.py's
BROWSER_TALL, _browser and _touch_browser) */

/* the band, its title's detail at its right, a button in it */
#define TALL_BAND 40
/* a screen of background="ce" (GOAT H1's Settings, as ce10 draws it): CE's own band, its line at 70 as
the PC version's gradient's, so that the title is under the title band's top (CE-STYLE C30's edge margin, 17);
the band and all under it (its title, detail and button, the tabs, the table and the panel) this much lower,
the rows' and the panel's foot where they were (on a touchscreen, the tall layout's own) */
#define TALL_CE_BAND_DROP 30
/* and its footer, as ce10 draws it: the gradient's footer's line at 409 and its band to 443 (34, a prompt's
height and its gap each side), the scene under it; the bar, the rows' and the panel's foot this much higher */
#define TALL_CE_FOOT_LIFT 34
#define TALL_DETAIL_X 300
#define TALL_DETAIL_Y 11
#define TALL_DETAIL_WIDTH 312
/* port: (the band's detail where a click on it opens something, "N
CHANGES": a chevron pointing down before its words, this wide and tall,
this far from them; while the pointer is over it, its words white and the
footer buttons' frame round chevron and words, this far past them; this
tall, its box's; user 2026-11-24 item 22) */
#define TALL_DETAIL_CHEVRON_WIDTH 7.0f
#define TALL_DETAIL_CHEVRON_HEIGHT 4.0f
#define TALL_DETAIL_CHEVRON_GAP 4.0f
#define TALL_DETAIL_FRAME_PAD 6.0f
#define TALL_DETAIL_HEIGHT 18.0f
#define TALL_DETAIL_BLUE 0xFF6F9CD0UL
/* (the band's button's left: 172 wide (blocks.xml) for the controller's View
cap, wider than the keyboard's F1, clear of the title at 4:3) */
#define TALL_BUTTON_X 270
#define TALL_BUTTON_Y 8
#define TALL_BUTTON_WIDTH 172
/* the tabs: their strip's top, the first's left, each's step and width;
their keys' prompts at the screen's margin and after the last */
#define TALL_TABS_Y 46
#define TALL_TABS_X 56
#define TALL_TAB_STEP 88
#define TALL_TAB_WIDTH 86
#define TALL_TAB_KEY_X 24
/* the table: its left and width, its titles' top, the line under them, the
rows' top, height and step, the bottom they end over (the panel's) */
#define TALL_TABLE_X 28
#define TALL_TABLE_WIDTH 404
#define TALL_TITLES_Y 74
#define TALL_LINE_Y 88
#define TALL_ROWS_Y 92
#define TALL_ROW_HEIGHT 24
/* (a symbol cell's: its legend this far into its column and its cap,
which is from this far below the row's top to this far) */
#define TALL_SYMBOL_INSET 6
#define TALL_SYMBOL_TOP 3
#define TALL_SYMBOL_BOTTOM 21
/* port: a cell's swatch (menu_table_cell's swatch): a rounded square before
its words, as tall as a symbol's cap, its corners as round as a plate's in
proportion (TALL_PLATE_TAB_RADIUS to the plate's height), the words in past
it by its width and a gap (user 2026-11-24 item 10) */
#define TALL_SWATCH_SIZE (TALL_SYMBOL_BOTTOM - TALL_SYMBOL_TOP - 4)
#define TALL_SWATCH_RADIUS 4.0f
#define TALL_SWATCH_ROOM (TALL_SWATCH_SIZE + 6)
/* port: a row's pin mark (menu_table_cell's pin, a table's pin): a map pin
(menu_shape_pin) its head's radius, in the plate's left indent before its
label, PIN_ROOM before the label's words; a row under no heading takes that
room before its words (user 2026-11-24 item 17) */
#define TALL_PLATE_PIN_RADIUS 3.0f
#define TALL_PLATE_PIN_ROOM 14
#define TALL_PLATE_PIN_HOLLOW 0xB0FFFFFFUL
#define TALL_ROWS_BOTTOM 436
/* a group's heading among the rows (the server browser's, the co-op list's):
the blocks' dim blue (blocks.xml's card subtitle's), 0xRRGGBBAA */
#define TALL_HEADING_COLOR 0x6F9CD0FFUL
#define TALL_TABLE_GROW 144
/* a row's cells: the first's left, the cells'
pictures' top in a row (16 units tall, in its middle; the gap between two
columns is theirs, <column gap>), the gap before a
pill or a lock after a cell's words, a lock's room, a ping's bars' width
and the gap before its number */
#define TALL_CELLS_X 6
#define TALL_CELL_ICON_Y 4
#define TALL_BADGE_GAP 4
#define TALL_BADGE_WIDTH 30
/* a control cell's (kind="control"): its bar's and segments' height and
corners, an arrow's room at each end of a bar, a pip's size and its gap
before its words, a segment's words' inset at least, and a segment's
width at least on a touchscreen (a tap's); in `blue` (CE-STYLE C1) at the
alphas of C11 to C13 (focused, then not), a third of them for a row not
enabled (C16), the chosen segment `row.fill.focus` ringed in `rim.row` */
#define TALL_CONTROL_HEIGHT 17
#define TALL_CONTROL_RADIUS 6.0f
#define TALL_CONTROL_ARROW 12
#define TALL_CONTROL_PIP_WIDTH 18
#define TALL_CONTROL_PIP_HEIGHT 10
#define TALL_CONTROL_PIP_GAP 6
#define TALL_CONTROL_INSET 3
#define TALL_CONTROL_TAP 48
/* a control cell's pill: as wide as its words and this each side, the
cells' pill's width at least */
#define TALL_CONTROL_PILL_PAD 5
#define TALL_CONTROL_BLUE 0x2996FFUL
#define TALL_CONTROL_FILL 102
#define TALL_CONTROL_FILL_FOCUSED 153
#define TALL_CONTROL_RING 110
#define TALL_CONTROL_RING_FOCUSED 140
#define TALL_CONTROL_NOTCH 85
/* port: a segmented control's default's dot (R540, B4): its radius, its
centre's drop below the control's ring (clear of the words), its alpha */
#define TALL_CONTROL_DEFAULT_DOT 1.5f
#define TALL_CONTROL_DEFAULT_DOT_DROP 3.0f
#define TALL_CONTROL_DEFAULT_DOT_ALPHA 0xCCUL
#define TALL_CONTROL_CHOSEN 0x002244UL
#define TALL_CONTROL_CHOSEN_RING 0x2299FFUL
#define TALL_SLIDER_THUMB 0x8CC8FFUL
#define TALL_SLIDER_THUMB_WIDTH 8.0f
#define TALL_SLIDER_THUMB_RADIUS 2.5f
#define TALL_CONTROL_WORDS 0xCCCCCCFFUL
#define TALL_CONTROL_WORDS_BLUE 0x2895FFFFUL
/* a tab's words, as blocks.xml's folder_tab (#FF2896FF) */
#define TALL_TAB_WORDS_BLUE 0x2896FFFFUL
/* a table of plates (style="plate", GOAT H1's Settings as ce10 draws it):
each row a rounded plate with no picture, a step apart, its cells from in
its left; its fill, the focused or chosen one's fill and ring, a row with
a change waiting's bar at its left (C15), the colour under a plate (a row
not enabled's words a third of the way from it, C16); a value's arrows,
the room each takes and their alpha; the step a hair under the CE's list
rows' (PC-1D23D595's, 33 at 480; M7 item 11): 29, the rows a little closer
(user 2026-11-24 item 20, 31; feedback 2026-11-24-b, 29: a gap of 5 between
plates TALL_ROW_HEIGHT high; headings are rows, so their steps with them) */
#define TALL_PLATE_STEP 29
#define TALL_PLATE_CELLS_X 14
/* a table of plates' screen title moved right, in line with its rows' words
(M6 item 6) */
#define TALL_PLATE_TITLE_SHIFT 17
/* (a plate as the CE's option rows (option-row, Box-Styles: radius 10 at
24 tall, #000021 at 0.6); the focused one as its selection tab
(list-selection-tab: 2 tall again, a 2 ring of #2896FF round #000C21, its
outer corners 9.75), running into the panel (list-detail-panel: corners
8.75, the same ring and fill, open where the tab meets it) */
#define TALL_PLATE_RADIUS 10.0f
#define TALL_PLATE_FOCUSED 0xFF000C21UL
#define TALL_PLATE_RING 0xFF2896FFUL
#define TALL_PLATE_EDGE 2.0f
#define TALL_PLATE_TAB_RADIUS 10.0f
#define TALL_PLATE_PANEL_RADIUS 9.0f
/* (where the focused plate's tab meets the panel: its top or foot edge
meets the panel's left edge in a square inner corner, OG's (two rings
overlapping: no fillet; the user's decision, 2026-11-24); 0, a corner) */
#define TALL_PLATE_JOIN_RADIUS 0.0f
/* port: a table scrolling by the pixel (M5): its rows' cut past its window
(the focused plate's ring), and its thumb: its gap from the rows, width,
least height and colour (ARGB) */
#define TALL_ROWS_CUT_OVER 2
/* port: how far in from the rows window's top and bottom a row scrolled part
past it fades in from nothing (user 2026-11-24 item 13: short, so that little
of its words is hidden) */
#define TALL_ROWS_FADE 8
#define TALL_THUMB_GAP 3.0f
#define TALL_THUMB_WIDTH 2.0f
#define TALL_THUMB_LEAST 16.0f
#define TALL_THUMB_COLOR 0xAA2299FFUL
/* port: (the thumb's grip past its drawn width, to its right: a press there
or on its track takes it, feedback 2026-11-24-b) */
#define TALL_THUMB_GRIP 6
/* port: (the thumb's width with the pointer on it or its grip, or held:
wider, into its grip, so that it reads as one to take; grown over
TALL_THUMB_GROW_MS, user 2026-11-26 item 1) */
#define TALL_THUMB_WIDE 5.0f
#define TALL_THUMB_GROW_MS 90.0f
/* port: (the middle button's autoscroll: no run within TALL_AUTO_DEAD of
its anchor, then TALL_AUTO_RATE units a second for each unit past it, up to
TALL_AUTO_MOST; its mark's radius) */
#define TALL_AUTO_DEAD 8
#define TALL_AUTO_RATE 6.0f
#define TALL_AUTO_MOST 1800.0f
#define TALL_AUTO_MARK 7.0f
/* port: a list pop-up's (style="list", M5; M7 item 15): in the middle of
the screen, its least width, its most rows in view (more scroll), its box's
room about its rows, its buttons' gap under them, and the box as the pause
menu's (pausebox2: corners 8.75, a 2 ring of #2896FF, its fill shaded down
at three quarters) */
#define TALL_LIST_LEAST 200
#define TALL_LIST_MOST 10
#define TALL_LIST_PAD 8.0f
#define TALL_LIST_BAR_GAP 8
#define TALL_LIST_RADIUS 8.75f
#define TALL_LIST_TOP 0xBF092549UL
#define TALL_LIST_FOOT 0xBF050D1CUL
/* port: (a plate's label under a heading among its rows, from the first
heading on: in by the OG's sub-options' indent, 35 to 66 in the 640
frame (PC-1D23D595's JOIN GAME rows); its heading's words the labels'
blue, M5 item 16) */
#define TALL_PLATE_INDENT 31
#define TALL_PLATE_BAR_X 5.0f
#define TALL_PLATE_BAR_INSET 5.0f
#define TALL_PLATE_SEEN 0x020A29UL
#define TALL_PLATE_ARROW_WIDTH 6.0f
#define TALL_PLATE_ARROW_HEIGHT 11.0f
#define TALL_PLATE_ARROW_ROOM 10
#define TALL_PLATE_ARROW_ALPHA 0x44UL
/* (the arrows' pictures: the CE's arrow_sm, dim (0) and lit (1): the
element library's SVGs; a list's row has a burger instead, M7 item 18) */
#define TALL_PLATE_ARROWS "pc\\goat\\arrow_sm"
/* (a row opening a list pop-up: a burger's bars, M7 item 18) */
#define TALL_PLATE_BURGER_WIDTH 12.0f
#define TALL_PLATE_BURGER_BAR 2.0f
/* a change's revert arrow (OPENS_REVERT, M7 item 4): an open loop as tall
as the arrows, three quarters of a turn, its line and its pieces, its head
at its right end pointing up (back, as undo's) */
#define TALL_PLATE_REVERT_LINE 1.5f
/* tabs drawn as folders (style="folder"): the current one's outline, its
top corners rounded, open at its foot into a line across the strip; its
fill (the brighter while the tabs have the focus); a marked tab's dot */
#define TALL_TAB_HEIGHT 22
/* (M6 item 9: the description panel's corners) */
#define TALL_FOLDER_RADIUS TALL_PLATE_PANEL_RADIUS
#define TALL_FOLDER_LINE 2.0f
#define TALL_FOLDER_REACH 8.0f
/* (a folder: ce10's, the taller than its words' tab, about them; the rows
under its line by a gap of their own) */
#define TALL_FOLDER_HEIGHT 29
#define TALL_FOLDER_GAP 9
#define TALL_FOLDER_FILL 0xFF000814UL
#define TALL_FOLDER_FOCUSED 0xFF002244UL
#define TALL_FOLDER_DOT 2.0f
#define TALL_FOLDER_DOT_GAP 4.0f
/* port: (M7 items 5 and 6: a folder as wide as its words, a pad each side,
and wider by the dot's room while marked; side by side, TALL_FOLDER_TAB_GAP
apart at least) */
#define TALL_FOLDER_PAD 12
#define TALL_FOLDER_TAB_GAP 2
#define TALL_FOLDER_DOT_ROOM ((short)(TALL_FOLDER_DOT_GAP + 2.0f * TALL_FOLDER_DOT))
#include "goat_menu_geometry.inc"
#define TALL_LOCK_WIDTH 14
#define TALL_BARS_WIDTH 24
#define TALL_BARS_GAP 2
/* (a title's arrow's room, and the gap before a search's glass) */
#define TALL_TITLE_ROOM 20
#define TALL_TITLE_RIGHT_ROOM 6
#define TALL_ARROW_GAP 2
#define TALL_SEARCH_GAP 2
/* the words for no rows, the button under them */
#define TALL_EMPTY_Y 220
#define TALL_EMPTY_HEIGHT 80
#define TALL_EMPTY_INSET 24
#define TALL_TABLE_BUTTON_Y 308
#define TALL_TABLE_BUTTON_WIDTH 164
/* the panel, its inner margin, its button's room at its foot */
#define TALL_PANEL_X 440
#define TALL_PANEL_Y 74
#define TALL_PANEL_WIDTH 172
#define TALL_PANEL_HEIGHT 362
#define TALL_PANEL_MOVE 38
#define TALL_PANEL_GROW 68
#define TALL_PANEL_INSET 12
#define TALL_PANEL_BUTTON_FOOT 10
/* a table of plates' panel text's one size (its font's size times this; M7
item 3: the same for every row, whatever its words' length, QUICK â€º
BRIGHTNESS's as the user tried it), its lines as many as the room over the
panel's foot holds at it */
#define TALL_PANEL_TEXT_STEP 0.875f
/* a table of plates' title's glow (CE's navy behind SETTINGS): its colour,
and its alpha at each distance out from the title's letters' box (in from
it below 0), as measured on CE's; its letters' box from where the title's
words are drawn (tall_title_glow), its top and foot under the box's top. CE's glow is cut off at its
band's line (y 70): an error of CE's, kept only for the comparison sheet
(TALL_TITLE_GLOW_CUT 1) */
#define TALL_TITLE_GLOW 0x00192EUL
/* a table of plates' footer prompts with the keyboard's or the pointer's
(halo_keyboard_prompts): each in CE's PC button frame (the element
library's button-frame, 126 by 20): its glow (radius 8), and inset 1.5 its
navy fill edged a unit wide (radius 6.5); each in CE's 128 wide slot
(CE-7FD8E939's buttons: 128 by 24, the frame inset 1 and in its middle, 2
apart, 2 from the screen's edges), wider only for words it cannot hold,
the words in its middle (screens/prompt_plate); with a controller's, its
gems and words in it */
#define TALL_FRAME_HEIGHT 20.0f
#define TALL_FRAME_RADIUS 8.0f
#define TALL_FRAME_INSET 1.5f
#define TALL_FRAME_GLOW 0x552299FFUL
#define TALL_FRAME_FILL 0xFF002244UL
#define TALL_FRAME_RING 0xFF2288FFUL
#define TALL_FRAME_SLOT 128
#define TALL_FRAME_SIDE 1.0f
#define TALL_FRAME_MARGIN 2
/* (the room either side of words too wide for the slot, as the frame's) */
#define TALL_FRAME_PAD 7
/* and the one the pointer is on (its focus): the element library's
focus-outline, 128 by 22 about the 126 by 20 frame, its edge three units
from out to in: light blue a unit out, white on the frame's edge, blue a
unit in (from its reference over a button), 0xAARRGGBB */
#define TALL_FRAME_FOCUS_OUT 0xFFBBDDFFUL
#define TALL_FRAME_FOCUS_EDGE 0xFFEEFFFFUL
#define TALL_FRAME_FOCUS_IN 0xFA3192F3UL
#define TALL_TITLE_GLOW_TOP 14.0f
#define TALL_TITLE_GLOW_FOOT 33.0f
#define TALL_TITLE_GLOW_CUT 0
#define TALL_TITLE_GLOW_STEPS 12
static real const tall_title_glow_outset[TALL_TITLE_GLOW_STEPS] =
	{ -8.0f, 0.0f, 10.0f, 15.0f, 19.0f, 21.0f, 24.0f, 27.6f, 31.0f, 37.0f, 43.0f, 50.0f };
static real const tall_title_glow_alpha[TALL_TITLE_GLOW_STEPS] =
	{ 0.81f, 0.454f, 0.25f, 0.164f, 0.126f, 0.10f, 0.076f, 0.05f, 0.038f, 0.025f, 0.013f, 0.0f };
#define TALL_PILL_HEIGHT 16
#define TALL_PILL_GAP 4
/* the bar: its top (the tall layout's footer: TALL_FOOTER from the foot),
its prompts' margin and the gap between them, their height and words' left */
#define TALL_BAR_Y 448
#define TALL_PROMPT_MARGIN 24
#define TALL_PROMPT_GAP 2
#define TALL_PROMPT_HEIGHT 24
#define TALL_PROMPT_TEXT_X 5
#define TALL_PROMPT_RIGHT_ROOM 4

/* a touchscreen's (_touch_browser's): a tap target's size, the gap between
two, the chips' top and left, the rows' top and width, the panel beside
them, the search at the top's right, the bar's top and its buttons' widths */
#define TOUCH_TAP 52
#define TOUCH_GAP 4
#define TOUCH_CHIPS_Y 76
#define TOUCH_CHIP_WIDTH 92
#define TOUCH_CHIP_STEP 98
#define TOUCH_CHIP_GROW 35
#define TOUCH_ROWS_Y 134
#define TOUCH_ROW_STEP 56
#define TOUCH_TABLE_WIDTH 364
#define TOUCH_ROWS_BOTTOM 410
#define TOUCH_DETAIL_X 66
#define TOUCH_DETAIL_Y 46
#define TOUCH_EMPTY_Y 230
#define TOUCH_TABLE_BUTTON_Y 316
#define TOUCH_TABLE_BUTTON_WIDTH 200
#define TOUCH_PANEL_X 400
#define TOUCH_PANEL_WIDTH 212
#define TOUCH_PANEL_HEIGHT 276
#define TOUCH_SEARCH_X 380
#define TOUCH_SEARCH_Y 18
#define TOUCH_SEARCH_WIDTH 176
#define TOUCH_SEARCH_MOVE (-102)
#define TOUCH_SEARCH_GROW 208
#define TOUCH_SEARCH_ICON 20
#define TOUCH_BAR_Y 414
#define TOUCH_PROMPT_WIDTH 136
#define TOUCH_BACK_WIDTH 110
#define TOUCH_PROMPT_GAP 6
#define TOUCH_MARGIN 28
/* (a heading's words in a touchscreen's row, on its first line) */
#define TOUCH_ROW_HEADING_Y 7

/* the panel's lines, one after another from its top (desktop, touch): the
first's gap, a heading's line, a text's line (a short text's and a long
text's), the gaps before pills (after a text), a pair (after
pills) and a text after a pair, a pill row's step, a pair's step */
#define PANEL_FIRST_GAP 12
#define TOUCH_PANEL_FIRST_GAP 10
#define PANEL_HEADING_LINE 24
#define TOUCH_PANEL_HEADING_LINE 22
#define PANEL_TEXT_LINE 22
#define PANEL_LONG_LINE 20
#define TOUCH_PANEL_TEXT_LINE 15
#define TOUCH_PANEL_LONG_LINE 21
#define PANEL_PILLS_GAP 4
#define TOUCH_PANEL_PILLS_GAP 2
#define PANEL_PAIR_GAP 3
#define PANEL_AFTER_PAIR_GAP 7
#define PANEL_PILL_STEP 20
#define PANEL_PAIR_STEP 22
#define PANEL_PAIR_LABEL_Y 3
#define PANEL_PAIR_LABEL_WIDTH 70
/* a table's lanes (lanes="2", the lobby's teams), side by side, as the
generated lobby's columns (tools/port_settings.py's LOBBY_*): the gap
between two, each its panel from the titles' top (a touchscreen's, the
chips') to the rows' bottom, its title and detail at its top, its rows under
them, each 8 in from its sides; a row's cells' words and dot in it */
#define TALL_LANE_GAP 12
#define TALL_LANE_TITLE_X 12
#define TALL_LANE_TITLE_Y 8
#define TALL_LANE_DETAIL_Y 12
#define TALL_LANE_DETAIL_WIDTH 90
#define TALL_LANE_ROWS_TOP 36
#define TALL_LANE_ROW_STEP 20
#define TALL_LANE_ROW_HEIGHT 18
#define TALL_LANE_ROW_INSET 8
#define TALL_LANE_CELL_Y (-3)
#define TALL_LANE_DOT 8
/* (a lane's title's colour, by its tone: red's, blue's; the third, its
own) */
#define TALL_LANE_RED 0xFF6B5EFFUL
#define TALL_LANE_BLUE 0x5AA9FFFFUL
#define TALL_MAXIMUM_LANES 4
/* a panel's choice: its height, its label's width, its value's place
between the arrows from its left (past the label and a gap, so that its
words never run into the left arrow), the
arrows' size; a touchscreen's height; the panel's buttons' gap one over
another */
#define PANEL_CHOICE_HEIGHT 22
#define TOUCH_PANEL_CHOICE_HEIGHT 32
#define PANEL_CHOICE_LABEL_X 8
#define PANEL_CHOICE_LABEL_WIDTH 56
#define PANEL_CHOICE_LABEL_GAP 4
#define PANEL_CHOICE_VALUE_X (PANEL_CHOICE_LABEL_X + PANEL_CHOICE_LABEL_WIDTH + PANEL_CHOICE_LABEL_GAP)
#define PANEL_CHOICE_ARROW 6
#define PANEL_CHOICE_GAP 0
#define PANEL_BUTTON_GAP 4
#define TALL_MAXIMUM_PANEL_BUTTONS 4
/* a chat (<chat>, the lobby's) under the table, across it: its line's
height, the line typed's (a touchscreen's), its inner margin, the gap over
it; the on-screen keyboard's rows' height over the panel's foot */
#define TALL_CHAT_LINE 15
#define TOUCH_CHAT_LINE 16
#define TALL_CHAT_INPUT 20
#define TOUCH_CHAT_INPUT 40
#define TALL_CHAT_INSET 6
#define TALL_CHAT_GAP 8
#define TALL_CHAT_NAME_GAP 6
#define TALL_CHAT_KEYBOARD_ROW 30
#define TALL_MAXIMUM_CHAT_LINES 12
#define TALL_MAXIMUM_PANELS MENU_SCREEN_MAXIMUM_PANELS
/* a panel's <picture>: its least height (less room left, it is gone), its
shape (the menus' pictures', 140 by 114: menu_pictures.h) */
#define PANEL_PICTURE_LEAST 40
#define PANEL_PICTURE_WIDTH 140
#define PANEL_PICTURE_HEIGHT 114
#define PANEL_PICTURE_GAP 6
/* a tall screen's own <spartan>, a lineup over its table's lanes: its most
height, and the gap under it */
#define TALL_LINEUP_MOST 160
#define TALL_LINEUP_GAP 4
/* (its places' names: the line under the Spartans' feet, in its height,
and the gap between two places' names) */
#define TALL_LINEUP_NAME 14
#define TALL_LINEUP_NAME_GAP 4
/* (a <spartan>'s line: the gap before and after it) */
#define PANEL_SPARTAN_GAP 6
#define PANEL_SPARTAN_FEET 25

/* (the menus' sounds: menu_functions.c's) */
#define TALL_SOUND_FORWARD 2
#define TALL_SOUND_BACK 3

/* (16:9's width past the 640, and 21:9's past 16:9's: menu_tags.c's) */
#define TALL_PAST_EXTRA 286
/* (a ping's colours by how good: menu_functions.c's) */
#define TALL_MAXIMUM_ROWS 40
#define TALL_MAXIMUM_COLUMNS 8
#define TALL_MAXIMUM_SEARCHES 4
#define TALL_MAXIMUM_TABS 12
#define TALL_MAXIMUM_LINES 48
#define TALL_MAXIMUM_BOXES 760
#define TALL_MAXIMUM_TARGETS 128
#define TALL_MAXIMUM_PROMPTS 10
/* (an arrow's width in a key's cap, < or >: small_ui's) */
#define TALL_ARROW_LETTERS 6

/* small_ui's letters' advances (tools/port_settings.py's SMALL_UI_ADVANCES:
ui.map's font tag's), printable ASCII from the space, for the layout's
widths as the generator works them out */
static unsigned char const tall_small_advances[95] =
{
	4,3,7,10,8,13,9,6,5,5,7,8,3,5,3,6,9,6,9,9,10,9,9,8,9,9,3,3,6,7,6,8,11,10,10,9,10,8,7,10,10,4,9,9,8,11,10,10,9,
	10,10,9,9,11,9,12,9,10,9,5,6,4,8,7,5,8,8,7,9,7,5,9,9,4,5,7,4,12,8,8,8,9,6,8,6,9,7,11,7,8,7,6,4,5,8
};

static short tall_small_width(char const *text)
{
	short width = 0;

	for (; text && *text; text++)
	{
		unsigned char letter = (unsigned char)*text;

		width = (short)(width + (letter >= 32 && letter < 127 ? tall_small_advances[letter - 32] :
			tall_small_advances['W' - 32]));
	}
	return width;
}

/* ---------- the boxes: each widget's place and size, moved and grown on a
wide screen */

struct screen_box
{
	struct widget_instance *widget;
	/* its place at 4:3, and its move and growth at 16:9 (past it, as much
	again for each unit, the tall layout's past, unless centred) */
	short x, y;
	short dx, dw;
	boolean centred;
	/* its box (0: its definition's), its picture (NONE: its definition's) */
	short width, height;
	long picture;
	/* its words' colour, 0xRRGGBBAA (0: its own) */
	unsigned long color;
	/* (the box it is in, NONE: the screen; and where it is now, on the
	screen: a widget's offsets are from its parent's) */
	long parent;
	short at_x, at_y;
	/* port: (a row's label's room past its box this frame, to the arrow of
	the page its row opens: tall_label_reach) */
	short reach;
};

/* what a widget of the screen does when A, Start, a click or a tap is on it */
enum
{
	_target_tab,
	_target_title,
	_target_search_icon,
	_target_search_field,
	_target_search_clear,
	_target_row,
	_target_button,
	_target_choice,
	_target_chat,
};

struct screen_target
{
	struct widget_instance *widget;
	short kind;
	short index;
	char const *action;
};

struct screen_column
{
	struct menu_screen_block const *block;
	/* its place in a row and its title's, at 4:3, and their moves and
	growth at 16:9 */
	short x, width, move, grow;
	short title_x, title_width;
	struct widget_instance *title, *arrow_up, *arrow_down;
	/* (its search's: NONE for none) */
	short search;
};

struct screen_row_widgets
{
	/* (its lane, 0 for a table without) */
	short lane;
	struct widget_instance *row, *heading;
	struct widget_instance *text[TALL_MAXIMUM_COLUMNS], *badge[TALL_MAXIMUM_COLUMNS], *lock[TALL_MAXIMUM_COLUMNS],
		*picture[TALL_MAXIMUM_COLUMNS];
	/* (a symbol cell's cap, drawn under its words: its fill, 0xRRGGBBAA,
	0 for none; its shape; its words' width, this frame's) */
	unsigned long symbol_fill[TALL_MAXIMUM_COLUMNS];
	/* port: (its cell's swatch before its words, 0 for none; this frame's) */
	unsigned long swatch[TALL_MAXIMUM_COLUMNS];
	short symbol_shape[TALL_MAXIMUM_COLUMNS];
	short symbol_width[TALL_MAXIMUM_COLUMNS];
	/* (a control cell's, kind="control": its choices' words, a bar's value
	and arrows in the first three; its cell's place, as a box's x, move,
	width and growth, and the room at its left a pill takes, this frame's;
	and what it draws) */
	struct widget_instance *choice[TALL_MAXIMUM_COLUMNS][MENU_TABLE_CHOICES];
	short control_x[TALL_MAXIMUM_COLUMNS], control_move[TALL_MAXIMUM_COLUMNS],
		control_width[TALL_MAXIMUM_COLUMNS], control_grow[TALL_MAXIMUM_COLUMNS],
		control_room[TALL_MAXIMUM_COLUMNS], control_line[TALL_MAXIMUM_COLUMNS];
	short control[TALL_MAXIMUM_COLUMNS], control_count[TALL_MAXIMUM_COLUMNS],
		control_value[TALL_MAXIMUM_COLUMNS], control_mark[TALL_MAXIMUM_COLUMNS],
		control_limit[TALL_MAXIMUM_COLUMNS], control_disabled[TALL_MAXIMUM_COLUMNS],
		control_focused[TALL_MAXIMUM_COLUMNS];
	/* (a pip's words' width, this frame's) */
	short control_words[TALL_MAXIMUM_COLUMNS];
	short control_pill[TALL_MAXIMUM_COLUMNS];
	/* (a plate's, style="plate": its value's arrows drawn, and what it
	opens (MENU_TABLE_OPENS_*: a list's down arrow in the place of its
	right one, a page's right one alone); the row a heading, with a change
	waiting, not enabled; this frame's) */
	short control_spin[TALL_MAXIMUM_COLUMNS], control_opens[TALL_MAXIMUM_COLUMNS];
	boolean plate_heading, plate_edited, plate_disabled;
	/* port: (a plate's row under a heading: its label in by
	TALL_PLATE_INDENT; this frame's) */
	boolean plate_under;
	/* port: (a heading that is the way back, its source's heading_click:
	a click or a tap on its words goes back; this frame's) */
	boolean plate_back;
	/* port: (its pin mark, menu_table_cell's pin: 0 none, 1 hollow while
	focused, 2 filled; this frame's) */
	short plate_pin;
};

struct screen_search
{
	struct menu_screen_block const *block;
	/* its parts: the glass (or the touchscreen's bar), the field typed
	into, its X; the title it takes the place of (NULL: none) */
	struct widget_instance *icon, *field, *clear, *title;
	/* the list its parts are in */
	struct widget_instance *list;
	short field_width_base, field_grow;
};

struct screen_line
{
	struct menu_screen_block const *block;
	struct widget_instance *widget, *label;
	/* (a choice's: its value and arrows, in its row) */
	struct widget_instance *value, *arrows[2];
	short width, grow;
	/* (a panel's line: its top as made, and its room, which the lines
	after it take while its if has no value; its panel; a picture's most
	height, its room as made, and a <spartan>'s, its screen's <spartan>) */
	short y, room;
	short panel;
	short most;
	long spartan;
	/* (a text's lines it does not fill now, in a panel with a picture: the
	picture's room, the lines after it moved up into it) */
	short spare;
};


struct screen_prompt
{
	struct menu_screen_block const *block;
	struct widget_instance *widget;
	char key[8];
	/* (the bar's: its width, and with the controller's pictures) */
	short width, grown;
	/* (a panel's last: filled, with its key, always, as the action A on
	the table's rows does too; else outlined, filled with its key only
	while it has the focus: tall_build_panel) */
	boolean filled;
};

/* a <panel> (one of a screen's, the first whose if has a value shown): its
block, its picture, its buttons, where its lines end and its buttons begin
as made */
struct screen_panel
{
	struct menu_screen_block const *block;
	struct widget_instance *widget;
	struct widget_instance *bars[TALL_MAXIMUM_PANEL_BUTTONS];
	struct screen_prompt buttons[TALL_MAXIMUM_PANEL_BUTTONS];
	long button_count;
	short lines_bottom;
};

struct screen_tall
{
	struct screen_box boxes[TALL_MAXIMUM_BOXES];
	long box_count;
	struct screen_target targets[TALL_MAXIMUM_TARGETS];
	long target_count;
	/* the values of the bindings, read once as the screen is made (the
	campaign's), and the rest each frame */
	struct screen_values values;
	/* the screen (the parts that take no focus), and its body (the rest) */
	struct widget_instance *owner, *body;
	/* the header's detail and the band's button (in a bar of its own, the
	body's first: the d-pad's and the stick's, up from the tabs, as well as
	the pointer's and its key's) */
	struct menu_screen_block const *header;
	/* how much lower the band and all under it are (TALL_CE_BAND_DROP, or 0) */
	short drop;
	/* how much higher the footer and the rows' and the panel's foot are (TALL_CE_FOOT_LIFT, or 0) */
	short lift;
	struct widget_instance *detail;
	/* port: (its View key's cap, left of its words while the pointer does
	not have the menus: tall_detail_key_frame; user 2026-11-24 item 22) */
	struct widget_instance *detail_key;
	struct widget_instance *header_bar;
	struct screen_prompt header_button;
	/* the tabs */
	struct menu_screen_block const *tabs;
	struct widget_instance *strip;
	struct menu_screen_block const *tab_blocks[TALL_MAXIMUM_TABS];
	struct widget_instance *tab_widgets[TALL_MAXIMUM_TABS];
	long tab_count;
	short tab_shown;
	struct widget_instance *tab_keys[2];
	/* (a strip of more tabs than fit the screen: how many fit, shown at
	once, and the first shown, which keeps the current one and the one
	focused among them) */
	short tab_fit, tab_first;
	/* port: (M6 item 10: where the strip is drawn, gliding by the pixel to
	its first shown (offset, in tabs, toward target), and the time of its
	last frame) */
	struct menu_scroll tab_glide;
	unsigned long tab_glide_at;
	/* (drawn as folders, style="folder", not on a touchscreen: each tab
	marked (its id in the tabs' marked binding) and its words' width, this
	frame's) */
	boolean folders;
	boolean tab_marked[TALL_MAXIMUM_TABS];
	/* port: (each tab hidden, its if's binding empty: no room in the strip,
	never stepped to; this frame's. GOAT H1's Settings' PINNED, while
	nothing is pinned: user 2026-11-24 item 16) */
	boolean tab_hidden[TALL_MAXIMUM_TABS];
	short tab_words[TALL_MAXIMUM_TABS];
	/* port: (M7 item 5: each folder's span, its dot's room in it, and its
	place along the strip from the first's) */
	short tab_span[TALL_MAXIMUM_TABS];
	long tab_along[TALL_MAXIMUM_TABS];
	/* the table */
	struct menu_screen_block const *table;
	struct menu_table_source const *source;
	struct widget_instance *titles, *line, *empty;
	struct screen_column columns[TALL_MAXIMUM_COLUMNS];
	long column_count;
	struct screen_row_widgets rows[TALL_MAXIMUM_ROWS];
	short row_count;
	short row_height, row_step, rows_y;
	/* (its rows plates, style="plate", not on a touchscreen) */
	boolean plates;
	/* port: (its rows scrolling by the pixel, M5: plates of a source that
	steps its own rows (menu_table_source's step), one lane, not on a
	touchscreen; the rows whole in its window (a slot more is made, cut at
	the window's edges), how far up the slots are drawn this frame, and the
	time of the last frame) */
	boolean scrolls;
	short rows_fit;
	short shift;
	unsigned long frame_at;
	/* port: (its tabs then: the tab shown, and the one the keyboard or a
	controller focused, as the strip was last moved to keep them; the wheel
	moves it, the pointer passing over a tab never does) */
	short tab_kept, tab_focus_kept;
	/* port: (a list pop-up's table, style="list": its rows' place and
	width, and its rows' foot; its buttons' width, side by side) */
	boolean listing;
	short list_x, list_width, list_bottom, list_foot, list_thumb, list_buttons;
	/* port: (and its sliders: the row whose bar the pointer holds, NONE
	none; whether the pointer was held last frame; the bars' last clicks,
	for a double click) */
	short drag_index;
	boolean drag_held;
	/* port: (where the press was, and whether the pointer has moved from it
	past a double click's slop since: only then is it a drag, which moves
	the bar; a click alone is the action's, user 2026-11-24 item 12) */
	short drag_x0;
	boolean drag_moved;
	/* port: (its scrollbar, feedback 2026-11-24-b: the thumb held by the
	left button, the pointer's y and the thumb's top at the press; the
	middle button's autoscroll running, from its anchor, the screen's) */
	boolean thumb_held;
	real thumb_wide;
	short thumb_y0;
	real thumb_top0;
	boolean auto_on;
	short auto_x, auto_y;
	struct menu_slider_drag slider_clicks;
	/* (a table of plates' panel text's scale: 1, or TALL_PANEL_TEXT_STEP where
	its words still run past the panel's foot: tall_panel_frame,
	menu_screen_text_scale) */
	real panel_scale;
	long panel_text_tag;
	/* (the title a table of plates' glow is drawn behind: tall_title_glow) */
	struct widget_instance *title;
	char title_text[MENU_SCREEN_MAXIMUM_TEXT];
	struct widget_instance *table_bar;
	struct screen_prompt table_button;
	struct menu_table_view view;
	/* its lanes: how many, the rows each has, and each one's block, panel,
	title and detail; the panel across them all, while a lane's label has
	no value (one lane then) */
	short lanes, lane_rows;
	struct menu_screen_block const *lane_blocks[TALL_MAXIMUM_LANES];
	struct widget_instance *lane_panels[TALL_MAXIMUM_LANES], *lane_titles[TALL_MAXIMUM_LANES],
		*lane_details[TALL_MAXIMUM_LANES];
	struct widget_instance *lane_span;
	/* (the focus put on the bar for want of a row: back on the first row
	that comes, unless it has been moved since) */
	boolean focus_waiting;
	/* (the body's focus last frame: which way the d-pad moved it onto the
	column titles, tall_titles_passed) */
	struct widget_instance *focus_last;
	/* its chat: its block and source, its height (the table's foot over it),
	its panel, each line's name and words, the line typed's place, and the
	layer its on-screen keyboard is drawn on, over the rest */
	struct menu_screen_block const *chat;
	struct menu_chat_source const *chat_source;
	short chat_height;
	struct widget_instance *chat_panel, *chat_names[TALL_MAXIMUM_CHAT_LINES], *chat_texts[TALL_MAXIMUM_CHAT_LINES];
	struct widget_instance *chat_input, *chat_keyboard;
	/* the searches (a column's, or the screen's), the one typed into */
	struct screen_search searches[TALL_MAXIMUM_SEARCHES];
	long search_count;
	short search_editing;
	/* the panels, their lines; the one shown (NONE before the first frame)
	and its picture; the focus before another than the first was shown */
	struct screen_line lines[TALL_MAXIMUM_LINES];
	long line_count;
	struct screen_panel panels[TALL_MAXIMUM_PANELS];
	long panel_count;
	short panel_shown;
	struct widget_instance *panel_widget;
	struct widget_instance *panel_focus_before;
	/* its own <spartan>, a lineup over the table's lanes: the widget its
	Spartans are drawn at, its height, its screen's <spartan> (NONE: none) */
	struct widget_instance *lineup;
	short lineup_height;
	long lineup_spartan;
	/* (its places' names, under their Spartans: its names' binding, NULL
	for none) */
	char const *lineup_names_binding;
	struct widget_instance *lineup_names[MAXIMUM_MENU_SPARTAN_PLACES];
	/* the bar's prompts */
	struct widget_instance *bar;
	struct screen_prompt prompts[TALL_MAXIMUM_PROMPTS];
	long prompt_count;
	/* (the bar's prompts shown as it was last laid out, a bit of each) */
	unsigned long bar_shown;
};

/* the tall screens open, by their screen_open's place */
static struct screen_tall *tall_screens[SCREEN_MAXIMUM_OPEN];
static struct screen_tall tall_storage[2];

static struct screen_tall *tall_of(struct screen_open const *open)
{
	return tall_screens[open - screens.open];
}

/* a table of plates' panel text's scale, where it is drawn one size down
(tall_panel_frame): menu_screen_text_scale */
static boolean tall_text_scale(long definition_index, real *scale)
{
	long open_index;

	for (open_index = 0; definition_index != NONE && open_index < SCREEN_MAXIMUM_OPEN; open_index++)
	{
		struct screen_tall const *tall = screens.open[open_index].widget ? tall_screens[open_index] : NULL;

		if (tall && tall->plates && tall->panel_scale > 0.0f && tall->panel_scale < 1.0f &&
			definition_index == tall->panel_text_tag)
		{
			*scale = tall->panel_scale;
			return TRUE;
		}
	}
	return FALSE;
}

/* a move or growth of dx at 16:9 now (and past 16:9 as much again for each
unit, the tall layout's past: by the screen's edges' move for a move alone,
grows: by its whole width), none for a centred box */
static short tall_wide(short dx, boolean grows, boolean centred)
{
	short moved = ui_widget_port_wide_scale(dx, ui_widget_port_wide_extra());
	long past = (long)dx * TALL_PAST_EXTRA;

	if (centred || ui_widget_port_touch_menus())
		return moved;
	past = (past + (past < 0 ? -WIDE_LAYOUT_EXTRA / 2 : WIDE_LAYOUT_EXTRA / 2)) / WIDE_LAYOUT_EXTRA;
	return (short)(moved + ui_widget_port_past_scale((short)past, grows ? ui_widget_port_past_extra() :
		ui_widget_port_past_move()));
}

static struct screen_box *tall_box_of(struct screen_tall *tall, struct widget_instance const *widget)
{
	long index;

	for (index = 0; widget && index < tall->box_count; index++)
	{
		if (tall->boxes[index].widget == widget)
			return &tall->boxes[index];
	}
	return NULL;
}

/* a block's widget made in the parent at x, y (moved dx and dw wider at
16:9), as wide and tall as width and height (0: its own), kept as a box */
static struct widget_instance *tall_add(struct screen_tall *tall, struct widget_instance *parent, long tag, short x,
	short y, short dx, short dw, short width, short height)
{
	struct widget_instance *widget;
	struct screen_box *box;

	if (tag == NONE || !parent || tall->box_count >= TALL_MAXIMUM_BOXES)
		return NULL;
	widget = ui_widget_port_add_child(parent, tag, NULL);
	if (!widget)
		return NULL;
	box = &tall->boxes[tall->box_count++];
	memset(box, 0, sizeof(*box));
	box->widget = widget;
	box->x = x;
	box->y = y;
	box->dx = dx;
	box->dw = dw;
	box->width = width;
	box->height = height;
	box->picture = NONE;
	box->parent = NONE;
	{
		long index;

		for (index = 0; index < tall->box_count - 1; index++)
		{
			if (tall->boxes[index].widget == parent)
				box->parent = index;
		}
	}
	widget->horizontal_offset = x;
	widget->vertical_offset = y;
	return widget;
}

static void tall_target(struct screen_tall *tall, struct widget_instance *widget, short kind, short index,
	char const *action)
{
	if (!widget || tall->target_count >= TALL_MAXIMUM_TARGETS)
		return;
	tall->targets[tall->target_count].widget = widget;
	tall->targets[tall->target_count].kind = kind;
	tall->targets[tall->target_count].index = index;
	tall->targets[tall->target_count].action = action;
	tall->target_count++;
}

/* a picture of the menus' parts by its name and size ("main_menu/parts/
row_%dx%d"), NONE if there is none (the widget's own then) */
static long tall_picture(char const *format, short width, short height)
{
	char name[128];
	char tag_name[160];
	long index;

	snprintf(name, sizeof(name), format, width, height);
	snprintf(tag_name, sizeof(tag_name), "pc\\%s", name);
	for (index = 0; tag_name[index]; index++)
	{
		if (tag_name[index] == '/')
			tag_name[index] = '\\';
	}
	return tag_loaded(BITMAP_GROUP_TAG, tag_name);
}

static void tall_box_picture(struct screen_tall *tall, struct widget_instance *widget, char const *format, short width,
	short height)
{
	struct screen_box *box = tall_box_of(tall, widget);

	if (box)
		box->picture = tall_picture(format, width, height);
}

static void tall_centred(struct screen_tall *tall, struct widget_instance *widget)
{
	struct screen_box *box = tall_box_of(tall, widget);

	if (box)
		box->centred = TRUE;
}

/* a text's value now (UTF-8): its bindings filled; FALSE (empty) if one has
none */
static boolean tall_text(struct screen_tall *tall, char const *text, char *out, unsigned long size)
{
	if (!text)
	{
		out[0] = 0;
		return FALSE;
	}
	if (!menu_screen_text(text, screen_value, &tall->values, out, size))
	{
		out[0] = 0;
		return FALSE;
	}
	return TRUE;
}

/* a binding's value now ("" for none) */
static char const *tall_binding(struct screen_tall *tall, char const *name, char *out, unsigned long size)
{
	out[0] = 0;
	if (name && !screen_value(&tall->values, name, out, size))
		out[0] = 0;
	return out;
}

/* whether a block is shown now: its when holds, its if has a value */
static boolean tall_shown(struct screen_tall *tall, struct menu_screen_block const *block)
{
	char value[MENU_SCREEN_MAXIMUM_TEXT];

	if (!menu_screen_when(block->when))
		return FALSE;
	return !block->condition || tall_binding(tall, block->condition, value, sizeof(value))[0];
}

static void tall_text_set(struct widget_instance *widget, char const *utf8)
{
	if (widget)
		screen_text_set(widget, utf8);
}

static void visible_set_safe(struct widget_instance *widget, boolean visible)
{
	if (widget)
		widget->visible = visible;
}

/* the key's picture's name in a prompt's words ("%a-button") */
static char const *tall_key_picture(char const *key)
{
	static struct
	{
		char const *key;
		char const *picture;
	} const pictures[] =
	{
		{ "accept", "%a-button" }, { "back", "%b-button" }, { "x", "%x-button" }, { "y", "%y-button" },
		{ "lb", "%white-button" }, { "rb", "%black-button" }, { "lt", "%left-trigger" },
		{ "rt", "%right-trigger" }, { "r3", "%right-thumb" }, { "view", "%back-button" },
		{ "dpad", "%dpad-left%dpad-right" },
	};
	long index;

	/* (the D-pad's left and right: on the keyboard, its arrows' keys,
	ui_widget_port_menu_key) */
	for (index = 0; index < NUMBEROF(pictures); index++)
	{
		if (!strcmp(pictures[index].key, key))
			return pictures[index].picture;
	}
	return "%a-button";
}

/* the button a key is (input.h's gamepad buttons) */
static short tall_key_button(char const *key)
{
	static struct
	{
		char const *key;
		short button;
	} const buttons[] =
	{
		{ "accept", _gamepad_analog_button_a }, { "back", _gamepad_analog_button_b },
		{ "x", _gamepad_analog_button_x }, { "y", _gamepad_analog_button_y },
		{ "lb", _gamepad_analog_button_white }, { "rb", _gamepad_analog_button_black },
		{ "lt", _gamepad_analog_button_left_trigger }, { "rt", _gamepad_analog_button_right_trigger },
		{ "r3", _gamepad_binary_button_right_thumb }, { "view", _gamepad_binary_button_back },
	};
	long index;

	for (index = 0; key && index < NUMBEROF(buttons); index++)
	{
		if (!strcmp(buttons[index].key, key))
			return buttons[index].button;
	}
	return NONE;
}

/* the keyboard's key a prompt's button is drawn as, for its width: the
names ui_widget_port_menu_key gives, by xinput_sdl.c's keys (X is Tab in a
server browser, Del on GOAT H1's Settings, E elsewhere) */
static char const *tall_keyboard_key(char const *key)
{
	static struct
	{
		char const *key;
		char const *name;
	} const names[] =
	{
		{ "accept", "Enter" }, { "back", "Esc" }, { "y", "F" }, { "lb", "Q" }, { "rb", "E" },
		{ "lt", "L" }, { "rt", "R" }, { "r3", "/" }, { "view", "F1" },
	};
	long index;

	if (!strcmp(key, "x"))
		return halo_keyboard_browser_keys_active() ? "Tab" : halo_keyboard_menu_tabs_active() ? "Del" : "E";
	for (index = 0; index < NUMBEROF(names); index++)
	{
		if (!strcmp(names[index].key, key))
			return names[index].name;
	}
	return "E";
}

/* where a prompt's words end with the keyboard's key (port_settings.py's
prompt_words_end) and with the controller's picture (controller_prompt_end) */
static short tall_prompt_end(char const *key, char const *label, boolean controller)
{
	char spaced[MENU_SCREEN_MAXIMUM_TEXT];
	short advance;

	snprintf(spaced, sizeof(spaced), " %s", label);
	if (controller)
	{
		advance = !strcmp(key, "rt") ? 69 : !strcmp(key, "lt") ? 62 : !strcmp(key, "r3") ? 65 : !strcmp(key, "dpad") ?
			2 * 9 : 9;
	}
	else if (!strcmp(key, "dpad"))
	{
		/* (two keys' caps, the left arrow's and the right's, < and >:
		TALL_ARROW_LETTERS) */
		short width = (short)MAX(TALL_ARROW_LETTERS + 2 * 3, 19);

		width = (short)(width + (width - TALL_ARROW_LETTERS) % 2);
		advance = (short)(2 * (4 + width + 3));
	}
	else
	{
		short letters = tall_small_width(tall_keyboard_key(key));
		short width = (short)MAX(letters + 2 * 3, 19);

		width = (short)(width + (width - letters) % 2);
		advance = (short)(4 + width + 3);
	}
	return (short)(advance + tall_small_width(spaced));
}

/* ---------- making the screen */

static long tall_tag(char const *name)
{
	char tag_name[96];

	snprintf(tag_name, sizeof(tag_name), "pc\\screens\\%s", name);
	return tag_loaded(UI_WIDGET_DEFINITION_TAG, tag_name);
}

/* whether a table's rows take left and right (its left and right
actions; with display.goat_menus only: off, rows leave them to the menu as
stock does) */
static boolean tall_table_steps(struct screen_tall const *tall)
{
	return tall->table && (tall->table->left_action || tall->table->right_action) &&
		config_boolean("display.goat_menus");
}

/* the band: its detail, its button */
static void tall_build_header(struct screen_tall *tall, struct widget_instance *screen,
	struct menu_screen const *file, long header_index)
{
	struct menu_screen_block const *header = &file->blocks[header_index];
	boolean touch = ui_widget_port_touch_menus() != 0;
	long index;

	tall->header = header;
	if (header->empty)
	{
		/* port: (a screen whose View key does something: its detail a
		click presses View on, while it has words; M7 item 4's "N CHANGES") */
		boolean viewed = FALSE;

		for (index = 0; index < file->block_count; index++)
		{
			if (file->blocks[index].kind == MENU_SCREEN_BUTTON && file->blocks[index].key &&
				!strcmp(file->blocks[index].key, "view") && file->blocks[index].action)
			{
				viewed = TRUE;
			}
		}
		tall->detail = touch ?
			tall_add(tall, screen, tall_tag("header_detail_left"), TOUCH_DETAIL_X, TOUCH_DETAIL_Y, -106, 0, 0, 0) :
			tall_add(tall, screen, tall_tag(viewed ? "back_butn_header_detail" : "header_detail"), TALL_DETAIL_X,
				(short)(TALL_DETAIL_Y + tall->drop), 106, 0, TALL_DETAIL_WIDTH, 0);
		/* port: (its View key's cap in a text of its own, drawn from its
		left: a cap in the right-aligned words is measured as its token's
		letters, which cut them short; user 2026-11-24 item 22) */
		if (!touch && viewed)
		{
			tall->detail_key = tall_add(tall, screen, tall_tag("header_detail_left"), TALL_DETAIL_X,
				(short)(TALL_DETAIL_Y + tall->drop), 106, 0, 0, 0);
			tall_text_set(tall->detail_key, "%back-button");
			visible_set_safe(tall->detail_key, FALSE);
		}
	}
	for (index = 0; index < file->block_count; index++)
	{
		struct menu_screen_block const *button = &file->blocks[index];
		struct widget_instance *made;

		if (button->kind != MENU_SCREEN_BUTTON || button->parent != header_index || !menu_screen_when(button->when))
			continue;
		/* (in a bar, as the table's and the panel's buttons: the pointer
		clicks and taps only a list's items, and the screen is none; the
		body's first, so that the d-pad and the stick reach it as they reach
		every other focusable block, up from the tabs (or the first row), and
		A presses it) */
		tall->header_bar = tall_add(tall, tall->body, tall_tag("bar"), 0, (short)(TALL_BUTTON_Y + tall->drop), 0, 0,
			0, 0);
		made = tall_add(tall, tall->header_bar, screens.button_tag, TALL_BUTTON_X, (short)(TALL_BUTTON_Y + tall->drop),
			0, 0, 0, 0);
		tall_centred(tall, made);
		if (made)
			tall->header_bar->focused_child = made;
		tall->header_button.block = button;
		tall->header_button.widget = made;
		snprintf(tall->header_button.key, sizeof(tall->header_button.key), "%s", button->key);
		if (button->action)
			tall_target(tall, made, _target_button, NONE, button->action);
		break;
	}
}

/* the tabs: a strip of them (a touchscreen's chips), spread on a wide
screen, and their keys' prompts at either end */
static void tall_build_tabs(struct screen_tall *tall, struct widget_instance *screen, struct menu_screen const *file,
	long tabs_index)
{
	boolean touch = ui_widget_port_touch_menus() != 0;
	long index, count = 0, made_index = 0;
	short y = touch ? TOUCH_CHIPS_Y : (short)(TALL_TABS_Y + tall->drop);

	tall->tabs = &file->blocks[tabs_index];
	tall->folders = !touch && tall->tabs->style == MENU_SCREEN_STYLE_FOLDER;
	tall->tab_shown = NONE;
	tall->tab_first = 0;
	tall->tab_fit = (short)(touch ? (SCREEN_WIDTH - 2 * TOUCH_MARGIN + TOUCH_CHIP_STEP - TOUCH_CHIP_WIDTH) /
		TOUCH_CHIP_STEP : (SCREEN_WIDTH - 2 * TALL_TABS_X + TALL_TAB_STEP - TALL_TAB_WIDTH) / TALL_TAB_STEP);
	tall->strip = tall_add(tall, tall->body, tall_tag("tabs"), 0, y, 0, 0, 0, touch ? TOUCH_TAP : 0);
	for (index = 0; index < file->block_count; index++)
		count += file->blocks[index].kind == MENU_SCREEN_TAB && file->blocks[index].parent == tabs_index &&
			menu_screen_when(file->blocks[index].when);
	for (index = 0; tall->strip && index < file->block_count && made_index < TALL_MAXIMUM_TABS; index++)
	{
		struct menu_screen_block const *tab = &file->blocks[index];
		struct widget_instance *made;
		char label[MENU_SCREEN_MAXIMUM_TEXT];

		if (tab->kind != MENU_SCREEN_TAB || tab->parent != tabs_index || !menu_screen_when(tab->when))
			continue;
		if (touch)
		{
			made = tall_add(tall, tall->strip, tall_tag("chip"), (short)(TOUCH_MARGIN + made_index * TOUCH_CHIP_STEP), y,
				(short)(-106 + made_index * TOUCH_CHIP_GROW), TOUCH_CHIP_GROW, 0, 0);
		}
		else
		{
			made = tall_add(tall, tall->strip, tall_tag(tall->folders ? "folder_tab" : "tab"),
				(short)(TALL_TABS_X + made_index * TALL_TAB_STEP), y, 0, 0, 0, 0);
			/* (each moved by its part of 16:9's room, as Settings' tabs:
			rounded as the generator rounds them) */
			if (made)
			{
				long spread = MIN(count, tall->tab_fit);
				double exact = -106.0 + 212.0 * (double)MIN(made_index, spread - 1) / (double)(spread > 1 ? spread - 1 :
					1);

				tall_box_of(tall, made)->dx = (short)(exact < 0 ? -(long)(-exact + 0.5) : (long)(exact + 0.5));
			}
			tall_centred(tall, made);
		}
		if (!made)
			break;
		tall_text(tall, tab->label, label, sizeof(label));
		tall_text_set(made, label);
		tall->tab_blocks[made_index] = tab;
		tall->tab_widgets[made_index] = made;
		tall_target(tall, made, _target_tab, (short)made_index, tab->action);
		made_index++;
	}
	tall->tab_count = made_index;
	/* (more than fit: as many as fit shown, tall_tabs_frame's, the last
	key after the last of them) */
	if (made_index > tall->tab_fit)
		made_index = tall->tab_fit;
	/* (the keys that step them: the computer's, beside them) */
	if (!touch && made_index)
	{
		struct widget_instance *key;

		/* (M7 item 7: folders' keys, pictures of LB and RB to the engine,
		pressed by a click; the last at the room's right, as the first is at
		its left) */
		key = tall_add(tall, screen, tall_tag(tall->folders ? "white_butn_tab_key" : "tab_key"), TALL_TAB_KEY_X, y, -106,
			0, 0, 0);
		tall_centred(tall, key);
		tall_text_set(key, tall->folders ? "" : "%white-button");
		tall->tab_keys[0] = key;
		key = tall_add(tall, screen, tall_tag(tall->folders ? "black_butn_tab_key" : "tab_key"), tall->folders ?
			(short)(SCREEN_WIDTH - TALL_TABS_X + 2) : (short)(TALL_TABS_X + (made_index - 1) * TALL_TAB_STEP +
			TALL_TAB_WIDTH + 4), y, 106, 0, 0, 0);
		tall_centred(tall, key);
		tall_text_set(key, tall->folders ? "" : "%black-button");
		tall->tab_keys[1] = key;
	}
}

/* a search's parts: in a column's title (the glass after the title's
words, the field in the column's place, its X at the column's right), or
the screen's own at the top's right (a touchscreen's: its bar, its field,
its X beside them) */
static void tall_build_search(struct screen_tall *tall, struct menu_screen_block const *block,
	struct screen_column *column)
{
	struct screen_search *search;
	short index;

	if (tall->search_count >= TALL_MAXIMUM_SEARCHES || !menu_screen_when(block->when))
		return;
	index = (short)tall->search_count++;
	search = &tall->searches[index];
	memset(search, 0, sizeof(*search));
	search->block = block;
	if (column)
	{
		short y = (short)(TALL_TITLES_Y + tall->drop);
		short field_width = (short)(column->width - 16 - TALL_SEARCH_GAP);

		search->list = tall->titles;
		search->title = column->title;
		search->icon = tall_add(tall, tall->titles, tall_tag("search_icon"),
			(short)(TALL_TABLE_X + column->title_x + column->title_width), y, (short)(-106 + column->move), 0, 0, 0);
		search->field = tall_add(tall, tall->titles, tall_tag("search_field"), (short)(TALL_TABLE_X + column->x), y,
			(short)(-106 + column->move), column->grow, field_width, 0);
		tall_box_picture(tall, search->field, "main_menu/parts/outline_%dx%d", field_width, 16);
		search->clear = tall_add(tall, tall->titles, tall_tag("search_clear"),
			(short)(TALL_TABLE_X + column->x + column->width - 16), y, (short)(-106 + column->move + column->grow), 0,
			0, 0);
		search->field_width_base = field_width;
		search->field_grow = column->grow;
		column->search = index;
	}
	else
	{
		char label[MENU_SCREEN_MAXIMUM_TEXT];
		short icon_y = (TOUCH_TAP - TOUCH_SEARCH_ICON) / 2;

		search->list = tall_add(tall, tall->body, tall_tag("titles"), 0, TOUCH_SEARCH_Y, 0, 0, 0, TOUCH_TAP);
		search->icon = tall_add(tall, search->list, tall_tag("touch_search"), TOUCH_SEARCH_X, TOUCH_SEARCH_Y,
			TOUCH_SEARCH_MOVE, TOUCH_SEARCH_GROW, 0, 0);
		tall_add(tall, search->icon, tall_tag("touch_search_glass"), (short)(TOUCH_SEARCH_X + icon_y),
			(short)(TOUCH_SEARCH_Y + icon_y), TOUCH_SEARCH_MOVE, 0, 0, 0);
		tall_text(tall, block->label ? block->label : "SEARCH", label, sizeof(label));
		tall_text_set(search->icon, label);
		search->field = tall_add(tall, search->list, tall_tag("touch_search_field"), TOUCH_SEARCH_X, TOUCH_SEARCH_Y,
			TOUCH_SEARCH_MOVE, TOUCH_SEARCH_GROW, 0, 0);
		tall_add(tall, search->field, tall_tag("touch_search_glass"), (short)(TOUCH_SEARCH_X + icon_y),
			(short)(TOUCH_SEARCH_Y + icon_y), TOUCH_SEARCH_MOVE, 0, 0, 0);
		search->clear = tall_add(tall, search->list, tall_tag("touch_search_clear"),
			(short)(TOUCH_SEARCH_X + TOUCH_SEARCH_WIDTH + TOUCH_GAP), TOUCH_SEARCH_Y, 106, 0, 0, 0);
		tall_add(tall, search->clear, tall_tag("touch_search_cross"),
			(short)(TOUCH_SEARCH_X + TOUCH_SEARCH_WIDTH + TOUCH_GAP + icon_y), (short)(TOUCH_SEARCH_Y + icon_y), 106, 0,
			0, 0);
		search->field_width_base = TOUCH_SEARCH_WIDTH;
		search->field_grow = TOUCH_SEARCH_GROW;
	}
	tall_target(tall, search->icon, _target_search_icon, index, NULL);
	tall_target(tall, search->field, _target_search_field, index, NULL);
	tall_target(tall, search->clear, _target_search_clear, index, NULL);
	if (search->field)
		search->field->visible = FALSE;
	if (search->clear)
		search->clear->visible = FALSE;
}

static void tall_lanes_frame(struct screen_tall *tall);

/* the table's rows' foot: over its chat, if it has one */
static short tall_rows_bottom(struct screen_tall const *tall)
{
	short bottom = ui_widget_port_touch_menus() ? TOUCH_ROWS_BOTTOM : (short)(TALL_ROWS_BOTTOM - tall->lift);

	if (tall->listing)
		return tall->list_bottom;
	return (short)(tall->chat ? bottom - tall->chat_height - TALL_CHAT_GAP : bottom);
}

/* a table's lanes: their top (under the lineup, if the screen has one),
each one's width */
static short tall_lanes_base(struct screen_tall const *tall)
{
	return ui_widget_port_touch_menus() ? TOUCH_CHIPS_Y : (short)(TALL_TITLES_Y + tall->drop);
}

static short tall_lanes_top(struct screen_tall const *tall)
{
	return (short)(tall_lanes_base(tall) + (tall->lineup_height ? tall->lineup_height + TALL_LINEUP_GAP : 0));
}

static short tall_lane_width(short table_width, short lanes)
{
	return (short)((table_width - (lanes - 1) * TALL_LANE_GAP) / lanes);
}

/* a table's lanes (its <lane>s, in order): each its panel (a team's, by
its tone), its title at its top's left and its detail at its right; and
the panel across them all, shown while a lane's label has no value */
static void tall_build_lanes(struct screen_tall *tall, struct menu_screen const *file, long table_index)
{
	boolean touch = ui_widget_port_touch_menus() != 0;
	short table_width = touch ? TOUCH_TABLE_WIDTH : TALL_TABLE_WIDTH;
	short lanes = tall->lanes, lane_width = tall_lane_width(table_width, lanes);
	short top = tall_lanes_top(tall), bottom = tall_rows_bottom(tall);
	short grow = (short)(TALL_TABLE_GROW / lanes);
	long index, lane = 0;

	tall->lane_span = tall_add(tall, tall->owner, tall_tag("lane"), TALL_TABLE_X, top, -106, TALL_TABLE_GROW,
		table_width, (short)(bottom - top));
	tall_box_picture(tall, tall->lane_span, "main_menu/parts/panel_%dx%d", table_width, (short)(bottom - top));
	visible_set_safe(tall->lane_span, FALSE);
	for (index = 0; index < file->block_count && lane < lanes; index++)
	{
		struct menu_screen_block const *block = &file->blocks[index];

		if (block->kind == MENU_SCREEN_LANE && block->parent == table_index)
			tall->lane_blocks[lane++] = block;
	}
	for (lane = 0; lane < lanes; lane++)
	{
		short x = (short)(TALL_TABLE_X + lane * (lane_width + TALL_LANE_GAP)), move = (short)(-106 + lane * grow);

		tall->lane_panels[lane] = tall_add(tall, tall->owner, tall_tag("lane"), x, top, move, grow, lane_width,
			(short)(bottom - top));
		tall_box_picture(tall, tall->lane_panels[lane], "main_menu/parts/team_panel_%dx%d", lane_width,
			(short)(bottom - top));
		tall->lane_titles[lane] = tall_add(tall, tall->owner, tall_tag("lane_title"), (short)(x + TALL_LANE_TITLE_X),
			(short)(top + TALL_LANE_TITLE_Y), move, 0, 0, 0);
		tall->lane_details[lane] = tall_add(tall, tall->owner, tall_tag("lane_detail"),
			(short)(x + lane_width - TALL_LANE_TITLE_X - TALL_LANE_DETAIL_WIDTH), (short)(top + TALL_LANE_DETAIL_Y),
			(short)(move + grow), 0, TALL_LANE_DETAIL_WIDTH, 0);
	}
}

/* the table: its columns' titles (the computer's), the line under them, its
rows (as many as fit over the panel's foot), each its cells, its words for
no rows and its button */
/* (whether a screen has a bar of buttons) */
static boolean tall_screen_buttons(struct menu_screen const *file)
{
	long index;

	for (index = 0; index < file->block_count; index++)
	{
		if (file->blocks[index].kind == MENU_SCREEN_BUTTONS)
			return TRUE;
	}
	return FALSE;
}

static void tall_build_table(struct screen_tall *tall, struct menu_screen const *file, long table_index)
{
	boolean touch = ui_widget_port_touch_menus() != 0;
	long index, column_index;
	short x = TALL_CELLS_X, move = 0;
	boolean first = TRUE;
	short table_width = touch ? TOUCH_TABLE_WIDTH : TALL_TABLE_WIDTH;

	tall->table = &file->blocks[table_index];
	/* (a table of plates': its columns from in its plates' left, with no
	titles) */
	tall->plates = !touch && (tall->table->style == MENU_SCREEN_STYLE_PLATE ||
		tall->table->style == MENU_SCREEN_STYLE_LIST) && tall->table->lanes < 2;
	tall->listing = tall->plates && tall->table->style == MENU_SCREEN_STYLE_LIST;
	if (tall->plates)
		x = TALL_PLATE_CELLS_X;
	/* (a table of lanes': its columns from its rows' left (in from its
	rounded end), with no titles) */
	if (tall->table->lanes > 1)
		x = TALL_LANE_ROW_INSET;
	for (index = 0; index < NUMBEROF(screen_source_names); index++)
	{
		if (tall->table->source && !strcmp(tall->table->source, screen_source_names[index]))
			tall->source = screen_sources[index];
	}
	/* (the columns' places: one after another, each moved by the growth of
	those before it) */
	for (index = 0; index < file->block_count && tall->column_count < TALL_MAXIMUM_COLUMNS; index++)
	{
		struct menu_screen_block const *block = &file->blocks[index];
		struct screen_column *column;
		short words;

		if (block->kind != MENU_SCREEN_COLUMN || block->parent != table_index || !menu_screen_when(block->when))
			continue;
		column = &tall->columns[tall->column_count++];
		memset(column, 0, sizeof(*column));
		if (!first)
			x = (short)(x + block->gap);
		first = FALSE;
		column->block = block;
		column->search = NONE;
		column->x = x;
		column->width = block->width;
		column->move = move;
		column->grow = block->grow;
		words = (short)(tall_small_width(block->label) + tall_small_width(block->label) % 2);
		if (block->right)
		{
			column->title_width = (short)MAX(block->width, words + TALL_TITLE_RIGHT_ROOM);
			column->title_x = (short)(x + block->width - column->title_width);
		}
		else
		{
			column->title_width = words;
			column->title_x = x;
		}
		x = (short)(x + block->width);
		move = (short)(move + block->grow);
	}
	/* (the titles, a searched column's with room for its glass) */
	if (!touch && tall->table->lanes < 2 && !tall->plates)
	{
		tall->titles = tall_add(tall, tall->body, tall_tag("titles"), 0, (short)(TALL_TITLES_Y + tall->drop), 0, 0, 0,
			0);
		for (column_index = 0; column_index < tall->column_count; column_index++)
		{
			struct screen_column *column = &tall->columns[column_index];
			struct menu_screen_block const *block = column->block;
			long child;
			boolean searched = FALSE;
			char label[MENU_SCREEN_MAXIMUM_TEXT];

			for (child = 0; child < file->block_count; child++)
				searched |= file->blocks[child].kind == MENU_SCREEN_SEARCH && file->blocks[child].parent ==
					column->block - file->blocks && menu_screen_when(file->blocks[child].when);
			if (searched)
				column->title_width = (short)(column->title_width + TALL_TITLE_ROOM);
			if (block->title_width)
			{
				column->title_width = block->title_width;
				if (block->right)
					column->title_x = (short)(column->x + block->width - column->title_width);
			}
			if (!block->label || !block->label[0])
				continue;
			column->title = tall_add(tall, tall->titles, tall_tag(block->right ? "title_right" : "title"),
				(short)(TALL_TABLE_X + column->title_x), (short)(TALL_TITLES_Y + tall->drop),
				(short)(-106 + column->move), searched || block->right ? 0 : column->grow, column->title_width, 0);
			tall_text(tall, block->label, label, sizeof(label));
			tall_text_set(column->title, label);
			if (block->sort)
				tall_target(tall, column->title, _target_title, (short)column_index, block->sort);
			column->arrow_up = tall_add(tall, column->title, tall_tag("sort_up"), (short)(TALL_TABLE_X + column->title_x),
				(short)(TALL_TITLES_Y + tall->drop), (short)(-106 + column->move), 0, 0, 0);
			column->arrow_down = tall_add(tall, column->title, tall_tag("sort_down"),
				(short)(TALL_TABLE_X + column->title_x), (short)(TALL_TITLES_Y + tall->drop),
				(short)(-106 + column->move), 0, 0, 0);
			for (child = 0; child < file->block_count; child++)
			{
				if (file->blocks[child].kind == MENU_SCREEN_SEARCH && file->blocks[child].parent ==
					column->block - file->blocks)
				{
					tall_build_search(tall, &file->blocks[child], column);
				}
			}
		}
		/* (titles that sort nothing and hold no search: words alone, which
		the focus passes over) */
		if (tall->titles)
		{
			boolean takes = tall->search_count > 0;

			for (column_index = 0; column_index < tall->column_count; column_index++)
				takes |= tall->columns[column_index].title && tall->columns[column_index].block->sort;
			tall->titles->disabled = !takes;
		}
		tall->line = tall_add(tall, tall->owner, tall_tag("table_line"), TALL_TABLE_X,
			(short)(TALL_LINE_Y + tall->drop), -106,
			TALL_TABLE_GROW, TALL_TABLE_WIDTH, 0);
		tall_box_picture(tall, tall->line, "main_menu/parts/line_%d", TALL_TABLE_WIDTH, 0);
	}
	/* (the rows: a table of lanes', each lane's under its title, as many
	as fit over its foot) */
	tall->lanes = (short)MAX(1, MIN(tall->table->lanes, TALL_MAXIMUM_LANES));
	if (tall->lanes > 1)
		tall_build_lanes(tall, file, table_index);
	tall->rows_y = touch ? TOUCH_ROWS_Y : (short)(TALL_ROWS_Y + tall->drop);
	tall->row_height = touch ? TOUCH_TAP : TALL_ROW_HEIGHT;
	tall->row_step = touch ? TOUCH_ROW_STEP : TALL_ROW_HEIGHT;
	if (tall->plates)
	{
		tall->rows_y = (short)(TALL_TITLES_Y + tall->drop);
		tall->row_step = TALL_PLATE_STEP;
		/* (under a folder: its gap under the folder's line) */
		if (tall->folders)
			tall->rows_y = (short)(TALL_TABS_Y + tall->drop + (TALL_TAB_HEIGHT + TALL_FOLDER_HEIGHT + 1) / 2 +
				TALL_FOLDER_GAP);
	}
	/* port: (a list pop-up's: in the middle of the screen (M7 item 15), as
	wide as the value that opened it, its columns or its least, as many rows
	as it lists up to its most, its buttons under them, the whole in the
	middle) */
	if (tall->listing)
	{
		struct menu_table_anchor const *anchor = &menu_table_popup_anchor;
		short fit = (short)PIN(anchor->rows, 1, TALL_LIST_MOST);
		short rows_height = (short)(fit * tall->row_step - (tall->row_step - tall->row_height));
		short thumb = (short)(anchor->rows > fit ? TALL_THUMB_GAP + TALL_THUMB_WIDTH : 0.0f);
		short height = (short)(rows_height + (tall_screen_buttons(file) ? TALL_LIST_BAR_GAP + PROMPT_TOP +
			TALL_PROMPT_HEIGHT : 0));

		struct screen_column const *last = &tall->columns[MAX(0, tall->column_count - 1)];
		short columns = (short)(tall->column_count ? last->x + last->width + tall->columns[0].x : 0);

		tall->list_width = (short)MAX(MAX(anchor->width, columns), TALL_LIST_LEAST);
		tall->list_thumb = thumb;
		tall->list_x = (short)(320 - (tall->list_width + thumb) / 2);
		tall->rows_y = (short)(240 - height / 2);
		tall->list_bottom = (short)(tall->rows_y + rows_height);
		tall->list_foot = tall->list_bottom;
	}
	tall->row_count = (short)MIN(TALL_MAXIMUM_ROWS, (tall_rows_bottom(tall) - tall->rows_y +
		tall->row_step - tall->row_height) / tall->row_step);
	if (tall->lanes > 1)
	{
		tall->rows_y = (short)(tall_lanes_top(tall) + TALL_LANE_ROWS_TOP);
		tall->row_height = TALL_LANE_ROW_HEIGHT;
		tall->row_step = TALL_LANE_ROW_STEP;
		tall->lane_rows = (short)MIN(TALL_MAXIMUM_ROWS / tall->lanes, (tall_rows_bottom(tall) -
			tall->rows_y + tall->row_step - tall->row_height) / tall->row_step);
		tall->row_count = (short)(tall->lane_rows * tall->lanes);
	}
	/* port: (a table scrolling by the pixel: a slot more than fit, the
	slot partly in view at its foot as it scrolls) */
	tall->scrolls = tall->plates && !touch && tall->source && tall->source->step && tall->lanes < 2;
	tall->rows_fit = tall->row_count;
	if (tall->scrolls)
		tall->row_count = (short)MIN(TALL_MAXIMUM_ROWS, tall->row_count + 1);
	for (index = 0; index < tall->row_count; index++)
	{
		struct screen_row_widgets *row = &tall->rows[index];
		short lane = (short)(tall->lanes > 1 ? index / tall->lane_rows : 0);
		short y = (short)(tall->rows_y + (tall->lanes > 1 ? index % tall->lane_rows : index) * tall->row_step);
		short row_x = TALL_TABLE_X, row_width = table_width, row_move = -106, row_grow = TALL_TABLE_GROW;
		boolean laned = tall->lanes > 1;

		memset(row, 0, sizeof(*row));
		row->lane = lane;
		if (laned)
		{
			short lane_width = tall_lane_width(table_width, tall->lanes);

			row_x = (short)(TALL_TABLE_X + lane * (lane_width + TALL_LANE_GAP) + TALL_LANE_ROW_INSET);
			row_width = (short)(lane_width - 2 * TALL_LANE_ROW_INSET);
			row_grow = (short)(TALL_TABLE_GROW / tall->lanes);
			row_move = (short)(-106 + lane * row_grow);
		}
		else if (tall->listing)
		{
			row_x = tall->list_x;
			row_width = tall->list_width;
			row_move = 0;
			row_grow = 0;
		}
		row->row = tall_add(tall, tall->body, tall_tag(laned ? "lane_row" : touch ? "touch_row" : tall->plates ?
			(tall_table_steps(tall) ? "plate_step_row" : "plate_row") : tall_table_steps(tall) ? "step_row" : "row"),
			row_x, y, row_move, row_grow, row_width, laned ? tall->row_height : 0);
		if (!row->row)
			break;
		/* (a plate no picture: tall_plate_draw) */
		if (!tall->plates)
			tall_box_picture(tall, row->row, laned ? "main_menu/parts/lane_row_%dx%d" : touch ?
				"main_menu/parts/touch_row_%dx%d" : "main_menu/parts/row_%dx%d", row_width, tall->row_height);
		tall_target(tall, row->row, _target_row, (short)index, tall->table->action);
		row->row->visible = FALSE;
		for (column_index = 0; column_index < tall->column_count; column_index++)
		{
			struct screen_column const *column = &tall->columns[column_index];
			struct menu_screen_block const *block = column->block;
			short cx = (short)(TALL_TABLE_X + column->x), cy = y, cw = column->width;
			short cmove = (short)(-106 + column->move), cgrow = column->grow;
			short icon_y = TALL_CELL_ICON_Y;
			boolean large = FALSE;

			if (laned)
			{
				/* (in its lane's row, from the row's left: its columns' moves
				and growth the lane's; on a touchscreen, its touch place's x,
				width, move and growth, where it has one) */
				cx = (short)(row_x + column->x);
				cy = (short)(y + TALL_LANE_CELL_Y);
				cmove = (short)(row_move + column->move);
				icon_y = (short)(-TALL_LANE_CELL_Y + (tall->row_height - TALL_LANE_DOT) / 2);
				if (touch && block->touch_width)
				{
					cx = (short)(row_x + block->touch_x);
					cw = block->touch_width;
					cmove = (short)(row_move + block->touch_move);
					cgrow = block->touch_grow;
				}
			}
			else if (tall->listing)
			{
				/* port: (a list pop-up's: each its own width from its row's
				left, the last on to its row's right, in from it as the first
				is from its left) */
				cx = (short)(row_x + column->x);
				if (column_index == tall->column_count - 1)
					cw = (short)MAX(8, row_width - column->x - tall->columns[0].x);
				else
					cw = column->width;
				cmove = 0;
				cgrow = 0;
			}
			else if (touch)
			{
				if (!block->touch_width)
					continue;
				cx = (short)(TALL_TABLE_X + block->touch_x);
				cy = (short)(y + block->touch_y);
				cw = block->touch_width;
				cmove = (short)(-106 + block->touch_move);
				cgrow = block->touch_grow;
				icon_y = 0;
				large = block->touch_y < 20 && block->cell != MENU_SCREEN_CELL_STAR;
			}
			switch (block->cell)
			{
			case MENU_SCREEN_CELL_STAR:
				row->picture[column_index] = tall_add(tall, row->row, tall_tag("cell_star"), cx, (short)(cy + icon_y),
					cmove, 0, 0, 0);
				break;
			case MENU_SCREEN_CELL_DOT:
				row->picture[column_index] = tall_add(tall, row->row, tall_tag("cell_dot"), cx, (short)(cy + icon_y),
					cmove, 0, 0, 0);
				break;
			case MENU_SCREEN_CELL_SWATCH:
				row->picture[column_index] = tall_add(tall, row->row, tall_tag("cell_swatch"), cx,
					(short)(cy + icon_y), cmove, 0, 0, 0);
				break;
			case MENU_SCREEN_CELL_SYMBOL:
				/* (its words, the legend, inside its cap: tall_symbol_draw) */
				row->text[column_index] = tall_add(tall, row->row, tall_tag("cell"), (short)(cx + TALL_SYMBOL_INSET),
					cy, cmove, 0, (short)MAX(cw - 2 * TALL_SYMBOL_INSET, 8), 0);
				break;
			case MENU_SCREEN_CELL_CONTROL:
			{
				/* (its words, right or left, as a column of words' are; a
				control's choices' words, placed each frame, its place's) */
				short choice;

				row->text[column_index] = tall_add(tall, row->row, tall_tag(touch && !laned ? (large ?
					(block->right ? "touch_cell_large_right" : "touch_cell_large") : (block->right ?
					"touch_cell_right" : "touch_cell")) : block->right ? "cell_right" : "cell"), cx, cy, cmove, cgrow,
					cw, 0);
				row->badge[column_index] = tall_add(tall, row->row, tall_tag("cell_pill"), cx,
					(short)(cy + (touch && !laned ? 2 : icon_y)), cmove, 0, 0, 0);
				for (choice = 0; choice < MENU_TABLE_CHOICES; choice++)
				{
					row->choice[column_index][choice] = tall_add(tall, row->row, tall_tag(touch && !laned && large ?
						"touch_cell_large_centred" : "cell_centred"), cx, cy, cmove, 0, cw, 0);
					visible_set_safe(row->choice[column_index][choice], FALSE);
				}
				row->control_x[column_index] = cx;
				row->control_move[column_index] = cmove;
				row->control_width[column_index] = cw;
				row->control_grow[column_index] = cgrow;
				row->control_line[column_index] = (short)(touch && !laned ? (large ? 20 : 16) : 24);
				break;
			}
			case MENU_SCREEN_CELL_PING:
				row->picture[column_index] = tall_add(tall, row->row, tall_tag("cell_bars"), cx,
					(short)(cy + icon_y - (touch && !laned ? 1 : 0)), cmove, 0, 0, 0);
				row->text[column_index] = tall_add(tall, row->row, tall_tag(touch && !laned ? "touch_cell_right" :
					"cell_right"), cx, cy, cmove, cgrow, cw, 0);
				break;
			default:
				row->text[column_index] = tall_add(tall, row->row, tall_tag(touch && !laned ? (large ? (block->right ?
					"touch_cell_large_right" : "touch_cell_large") : (block->right ? "touch_cell_right" : "touch_cell")) :
					block->right ? "cell_right" : "cell"), cx, cy, cmove, cgrow, cw, 0);
				row->badge[column_index] = tall_add(tall, row->row, tall_tag("cell_badge"), cx,
					(short)(cy + (touch && !laned ? 2 : icon_y)), cmove, 0, 0, 0);
				row->lock[column_index] = tall_add(tall, row->row, tall_tag("cell_lock"), cx,
					(short)(cy + (touch && !laned ? 2 : icon_y)), cmove, 0, 0, 0);
				break;
			}
		}
		/* (a heading's words, across the row from the first column of
		words; a table of lanes has none) */
		if (laned)
			continue;
		{
			short from = 0, to = table_width;

			for (column_index = 0; column_index < tall->column_count; column_index++)
			{
				if (tall->columns[column_index].block->cell != MENU_SCREEN_CELL_STAR)
				{
					from = touch ? tall->columns[column_index].block->touch_x : tall->columns[column_index].x;
					break;
				}
			}
			if (tall->column_count && !touch)
				to = (short)(tall->columns[tall->column_count - 1].x + tall->columns[tall->column_count - 1].width);
			row->heading = touch ?
				tall_add(tall, row->row, tall_tag("touch_cell_large"), (short)(TALL_TABLE_X + from),
					(short)(y + TOUCH_ROW_HEADING_Y), -106, TALL_TABLE_GROW, (short)(table_width - 2 * from), 0) :
				tall_add(tall, row->row, tall_tag("cell"), (short)(TALL_TABLE_X + from), y, -106, TALL_TABLE_GROW,
					(short)(to - from), 0);
			if (row->heading)
				row->heading->visible = FALSE;
		}
	}
	/* (its words for none, its button under them) */
	tall->empty = tall_add(tall, tall->owner, tall_tag("table_empty"), TALL_TABLE_X + TALL_EMPTY_INSET,
		touch ? TOUCH_EMPTY_Y : TALL_EMPTY_Y, -106, TALL_TABLE_GROW, (short)(table_width - 2 * TALL_EMPTY_INSET),
		TALL_EMPTY_HEIGHT);
	if (tall->empty)
		tall->empty->visible = FALSE;
}

/* the table's button (under its words for none: CLEAR SEARCH), in a bar of
its own in the body */
static void tall_build_table_button(struct screen_tall *tall, struct menu_screen const *file, long table_index)
{
	boolean touch = ui_widget_port_touch_menus() != 0;
	short table_width = touch ? TOUCH_TABLE_WIDTH : TALL_TABLE_WIDTH;
	long index;

	for (index = 0; index < file->block_count; index++)
	{
		struct menu_screen_block const *button = &file->blocks[index];
		short width = touch ? TOUCH_TABLE_BUTTON_WIDTH : TALL_TABLE_BUTTON_WIDTH;
		short y = touch ? TOUCH_TABLE_BUTTON_Y : TALL_TABLE_BUTTON_Y;
		short x = (short)(TALL_TABLE_X + (table_width - width) / 2);
		char label[MENU_SCREEN_MAXIMUM_TEXT];
		char text[MENU_SCREEN_MAXIMUM_TEXT];

		if (button->kind != MENU_SCREEN_BUTTON || button->parent != table_index || !menu_screen_when(button->when))
			continue;
		tall->table_bar = tall_add(tall, tall->body, tall_tag("bar"), 0, y, 0, 0, 0, touch ? TOUCH_TAP : 0);
		tall->table_button.widget = tall_add(tall, tall->table_bar, tall_tag(touch ? "touch_button_do" : "table_button"),
			x, y, (short)(-106 + TALL_TABLE_GROW / 2), 0, width, 0);
		tall->table_button.block = button;
		snprintf(tall->table_button.key, sizeof(tall->table_button.key), "%s", button->key);
		tall_box_picture(tall, tall->table_button.widget, touch ? "main_menu/parts/touch_button_%dx%d" :
			"main_menu/parts/item_%dx%d", width, touch ? TOUCH_TAP : TALL_PROMPT_HEIGHT);
		tall_text(tall, button->label, label, sizeof(label));
		snprintf(text, sizeof(text), touch ? "%s%s" : "%s %s", touch ? "" : tall_key_picture(button->key), label);
		tall_text_set(tall->table_button.widget, text);
		if (button->action)
			tall_target(tall, tall->table_button.widget, _target_button, NONE, button->action);
		if (tall->table_bar)
		{
			tall->table_bar->visible = FALSE;
			tall->table_bar->focused_child = tall->table_button.widget;
		}
		break;
	}
}

/* a panel: its picture beside the table, its lines from its top, its
buttons at its foot. A screen's panels are in one place, each its own
lines, the first whose if has a value shown (tall_panel_frame) */
static void tall_build_panel(struct screen_tall *tall, struct screen_open *open, struct menu_screen const *file,
	long panel_index)
{
	boolean touch = ui_widget_port_touch_menus() != 0;
	short left = touch ? TOUCH_PANEL_X : TALL_PANEL_X;
	short top = touch ? TOUCH_ROWS_Y : (short)(TALL_PANEL_Y + tall->drop);
	short width = touch ? TOUCH_PANEL_WIDTH : TALL_PANEL_WIDTH;
	short height = touch ? TOUCH_PANEL_HEIGHT : (short)(TALL_PANEL_HEIGHT - tall->drop - tall->lift);
	short inner_x, inner_width = (short)(width - 2 * TALL_PANEL_INSET);
	short y, previous = NONE;
	short button_height = touch ? TOUCH_TAP : TALL_PROMPT_HEIGHT, buttons = 0;
	struct screen_panel *made_panel;
	struct widget_instance *panel;
	long index;

	if (tall->panel_count >= TALL_MAXIMUM_PANELS)
		return;
	made_panel = &tall->panels[tall->panel_count];
	memset(made_panel, 0, sizeof(*made_panel));
	/* (beside a table of lanes on a touchscreen, from the lanes' top, which
	have no chips over them) */
	if (touch && tall->lanes > 1)
	{
		height = (short)(height + top - tall_lanes_base(tall));
		top = tall_lanes_base(tall);
	}
	inner_x = (short)(left + TALL_PANEL_INSET);
	y = top;
	for (index = 0; index < file->block_count; index++)
		buttons += file->blocks[index].kind == MENU_SCREEN_BUTTON && file->blocks[index].parent == panel_index &&
			menu_screen_when(file->blocks[index].when);
	buttons = (short)MIN(buttons, TALL_MAXIMUM_PANEL_BUTTONS);
	made_panel->block = &file->blocks[panel_index];
	/* (beside a table of plates, no picture: its shape drawn,
	tall_plate_panel_draw) */
	panel = tall_add(tall, tall->owner, tall_tag(tall->plates ? "plate_panel" : "panel"), left, top, TALL_PANEL_MOVE,
		TALL_PANEL_GROW, width, height);
	if (!tall->plates)
		tall_box_picture(tall, panel, "main_menu/parts/panel_%dx%d", width, height);
	made_panel->widget = panel;
	visible_set_safe(panel, FALSE);
	if (!tall->panel_widget)
		tall->panel_widget = panel;
	tall->panel_count++;
	for (index = 0; panel && index < file->block_count; index++)
	{
		struct menu_screen_block const *block = &file->blocks[index];
		struct screen_line *line;
		short gap = 0;

		if (block->parent != panel_index || !menu_screen_when(block->when))
			continue;
		if (block->kind == MENU_SCREEN_BUTTON)
		{
			/* (its buttons one over another up from its foot, the last at
			the foot: the panel's action, filled with its key while it is
			not other than what A on the table's rows does (the browser's
			JOIN GAME); else (the lobby's START GAME, whose rows' A opens a
			player's card), and those over it, outlined, filled only while it
			has the focus, so that one thing looks focused) */
			long made = made_panel->button_count;
			boolean last = made == buttons - 1;
			char const *rows_action = NULL;
			long table;

			for (table = 0; table < file->block_count; table++)
			{
				if (file->blocks[table].kind == MENU_SCREEN_TABLE && menu_screen_when(file->blocks[table].when))
					rows_action = file->blocks[table].action;
			}
			last = last && !(rows_action && block->action && strcmp(rows_action, block->action));
			short button_y = (short)(top + height - TALL_PANEL_BUTTON_FOOT - (buttons - made) * button_height -
				(buttons - made - 1) * PANEL_BUTTON_GAP);
			struct screen_prompt *button = &made_panel->buttons[made];
			char label[MENU_SCREEN_MAXIMUM_TEXT];
			char text[MENU_SCREEN_MAXIMUM_TEXT];

			if (made >= buttons)
				continue;
			made_panel->bars[made] = tall_add(tall, tall->body, tall_tag("bar"), 0, button_y, 0, 0, 0, button_height);
			button->widget = tall_add(tall, made_panel->bars[made], tall_tag(touch ? "touch_button_large" : last ?
				"panel_button" : "panel_button_outline"), inner_x, button_y, TALL_PANEL_MOVE, TALL_PANEL_GROW,
				inner_width, 0);
			tall_box_picture(tall, button->widget, touch ? "main_menu/parts/touch_button_%dx%d" : last ?
				"main_menu/parts/button_%dx%d" : "main_menu/parts/outline_%dx%d", inner_width, button_height);
			button->block = block;
			button->filled = last;
			snprintf(button->key, sizeof(button->key), "%s", block->key);
			tall_text(tall, block->label, label, sizeof(label));
			/* (an outlined one its words alone) */
			snprintf(text, sizeof(text), touch || !last ? "%s%s" : "%s %s", touch || !last ? "" :
				tall_key_picture(block->key), label);
			tall_text_set(button->widget, text);
			if (block->action)
				tall_target(tall, button->widget, _target_button, NONE, block->action);
			if (made_panel->bars[made])
			{
				made_panel->bars[made]->visible = FALSE;
				made_panel->bars[made]->focused_child = button->widget;
			}
			made_panel->button_count++;
			continue;
		}
		if (tall->line_count >= TALL_MAXIMUM_LINES)
			break;
		/* (a choice: a row of its own in the body (the focus steps to it),
		its label at its left, its value between its arrows) */
		if (block->kind == MENU_SCREEN_CHOICE)
		{
			short choice_height = touch ? TOUCH_PANEL_CHOICE_HEIGHT : PANEL_CHOICE_HEIGHT;
			short value_x = (short)(inner_x + PANEL_CHOICE_VALUE_X), value_width = (short)(inner_width - PANEL_CHOICE_VALUE_X);
			char label[MENU_SCREEN_MAXIMUM_TEXT];

			y = (short)(y + (previous == NONE ? (touch ? TOUCH_PANEL_FIRST_GAP : PANEL_FIRST_GAP) : PANEL_CHOICE_GAP));
			line = &tall->lines[tall->line_count++];
			memset(line, 0, sizeof(*line));
			line->block = block;
			line->panel = (short)(tall->panel_count - 1);
			line->spartan = NONE;
			line->y = y;
			line->room = choice_height;
			line->width = inner_width;
			line->grow = TALL_PANEL_GROW;
			line->widget = tall_add(tall, tall->body, tall_tag("choice"), inner_x, y, TALL_PANEL_MOVE, TALL_PANEL_GROW,
				inner_width, choice_height);
			tall_box_picture(tall, line->widget, "main_menu/parts/item_%dx%d", inner_width, choice_height);
			line->label = tall_add(tall, line->widget, tall_tag("choice_label"), (short)(inner_x + PANEL_CHOICE_LABEL_X),
				(short)(y + (choice_height - 16) / 2), TALL_PANEL_MOVE, 0, PANEL_CHOICE_LABEL_WIDTH, 0);
			tall_text(tall, block->label, label, sizeof(label));
			tall_text_set(line->label, label);
			line->arrows[0] = tall_add(tall, line->widget, tall_tag("choice_left"), value_x,
				(short)(y + (choice_height - 12) / 2), TALL_PANEL_MOVE, 0, 0, 0);
			line->value = tall_add(tall, line->widget, tall_tag("choice_value"), value_x, (short)(y + (choice_height - 16) / 2),
				TALL_PANEL_MOVE, TALL_PANEL_GROW, value_width, 0);
			line->arrows[1] = tall_add(tall, line->widget, tall_tag("choice_right"),
				(short)(value_x + value_width - PANEL_CHOICE_ARROW - 4), (short)(y + (choice_height - 12) / 2),
				(short)(TALL_PANEL_MOVE + TALL_PANEL_GROW), 0, 0, 0);
			visible_set_safe(line->widget, FALSE);
			if (line->widget)
				line->widget->disabled = TRUE;
			tall_target(tall, line->widget, _target_choice, (short)(tall->line_count - 1), block->right_action);
			y = (short)(y + choice_height);
			previous = MENU_SCREEN_CHOICE;
			continue;
		}
		/* (the Spartan: a line as tall as it, the original picture in its
		place, centred each frame (tall_panel_frame); a picture: a line as tall
		as its height at most, as wide as its shape, centred too) */
		if (block->kind == MENU_SCREEN_SPARTAN || block->kind == MENU_SCREEN_PICTURE)
		{
			boolean spartan = block->kind == MENU_SCREEN_SPARTAN;
			short line_height = (short)(touch ? block->touch_box_height : block->box_height);
			short line_width = (short)(line_height * (spartan ? SCREEN_SPARTAN_PICTURE_WIDTH : PANEL_PICTURE_WIDTH) /
				(spartan ? SCREEN_SPARTAN_PICTURE_HEIGHT : PANEL_PICTURE_HEIGHT));

			y = (short)(y + (previous == NONE ? (touch ? TOUCH_PANEL_FIRST_GAP : PANEL_FIRST_GAP) :
				spartan ? PANEL_SPARTAN_GAP : 0));
			line = &tall->lines[tall->line_count++];
			memset(line, 0, sizeof(*line));
			line->block = block;
			line->panel = (short)(tall->panel_count - 1);
			line->spartan = NONE;
			line->y = y;
			line->most = line_height;
			line->width = line_width;
			line->widget = tall_add(tall, tall->owner, spartan ? screens.spartan_tag : tall_tag("picture"),
				(short)(left + (width - line_width) / 2), y, TALL_PANEL_MOVE, 0, line_width, line_height);
			if (spartan)
			{
				/* (its feet drawn about a 25th of its height under its line's
				foot: the line after it that much lower) */
				line->room = (short)(line_height + line_height / PANEL_SPARTAN_FEET + PANEL_SPARTAN_GAP);
				if (screen_spartan_add(open, block, line->widget))
					line->spartan = open->spartan_count - 1;
			}
			else
			{
				struct screen_box *box = tall_box_of(tall, line->widget);

				line->room = (short)(line_height + PANEL_PICTURE_GAP);
				if (box)
					box->picture = tag_loaded(BITMAP_GROUP_TAG, !strcmp(block->picture, "missions") ?
						"ui\\shell\\bitmaps\\sp_levels" : "ui\\shell\\bitmaps\\mp_map_grafix");
			}
			visible_set_safe(line->widget, FALSE);
			y = (short)(y + line->room);
			previous = (short)block->kind;
			continue;
		}
		/* (the gap before it, by what is before it) */
		if (previous == NONE)
			gap = touch ? TOUCH_PANEL_FIRST_GAP : PANEL_FIRST_GAP;
		else if (block->kind == MENU_SCREEN_PILLS)
			gap = previous == MENU_SCREEN_PANEL_TEXT ? (touch ? TOUCH_PANEL_PILLS_GAP : PANEL_PILLS_GAP) : 0;
		else if (block->kind == MENU_SCREEN_PAIR)
			gap = previous == MENU_SCREEN_PILLS ? PANEL_PAIR_GAP : 0;
		else if (previous == MENU_SCREEN_PAIR)
			gap = PANEL_AFTER_PAIR_GAP;
		y = (short)(y + gap);
		if (block->kind == MENU_SCREEN_PILLS)
		{
			long pill_index;
			short x = 0, row = 0;
			boolean row_first = TRUE;

			for (pill_index = 0; pill_index < file->block_count && tall->line_count < TALL_MAXIMUM_LINES; pill_index++)
			{
				struct menu_screen_block const *pill = &file->blocks[pill_index];

				if (pill->kind != MENU_SCREEN_PILL || pill->parent != index)
					continue;
				if (x && x + pill->width > inner_width)
				{
					x = 0;
					y = (short)(y + PANEL_PILL_STEP);
					row++;
					row_first = TRUE;
				}
				line = &tall->lines[tall->line_count++];
				memset(line, 0, sizeof(*line));
				line->block = pill;
				/* (a row's room its first pill's: gone with a row whose pills
				all have no words) */
				line->most = row;
				line->room = (short)(row_first ? PANEL_PILL_STEP : 0);
				row_first = FALSE;
				line->panel = (short)(tall->panel_count - 1);
				line->spartan = NONE;
				line->y = y;
				line->widget = tall_add(tall, tall->owner, tall_tag("pill"), (short)(inner_x + x), y, TALL_PANEL_MOVE, 0,
					pill->width, 0);
				tall_box_picture(tall, line->widget, "main_menu/parts/pill_%d", pill->width, 0);
				visible_set_safe(line->widget, FALSE);
				x = (short)(x + pill->width + TALL_PILL_GAP);
			}
			y = (short)(y + PANEL_PILL_STEP);
			previous = MENU_SCREEN_PILLS;
			continue;
		}
		line = &tall->lines[tall->line_count++];
		memset(line, 0, sizeof(*line));
		line->block = block;
		line->panel = (short)(tall->panel_count - 1);
		line->spartan = NONE;
		line->width = inner_width;
		line->grow = TALL_PANEL_GROW;
		line->y = y;
		if (block->kind == MENU_SCREEN_PAIR)
		{
			line->widget = tall_add(tall, tall->owner, tall_tag("pair_value"), inner_x, y, TALL_PANEL_MOVE,
				TALL_PANEL_GROW, inner_width, 0);
			line->label = tall_add(tall, tall->owner, tall_tag("pair_label"), inner_x, (short)(y + PANEL_PAIR_LABEL_Y),
				TALL_PANEL_MOVE, 0, PANEL_PAIR_LABEL_WIDTH, 0);
			if (line->label)
			{
				char label[MENU_SCREEN_MAXIMUM_TEXT];

				tall_text(tall, block->label, label, sizeof(label));
				tall_text_set(line->label, label);
			}
			line->room = PANEL_PAIR_STEP;
			y = (short)(y + PANEL_PAIR_STEP);
		}
		else
		{
			boolean heading = block->kind == MENU_SCREEN_PANEL_HEADING;
			short lines = touch ? block->touch_lines : block->lines;
			short line_height = heading ? (touch ? TOUCH_PANEL_HEADING_LINE : PANEL_HEADING_LINE) :
				touch ? (lines > 2 ? TOUCH_PANEL_LONG_LINE : TOUCH_PANEL_TEXT_LINE) :
				lines > 2 ? PANEL_LONG_LINE : PANEL_TEXT_LINE;

			line->widget = tall_add(tall, tall->owner, tall_tag(heading ? "panel_heading" : "panel_text"), inner_x, y,
				TALL_PANEL_MOVE, TALL_PANEL_GROW, inner_width, (short)(lines * line_height));
			line->room = (short)(lines * line_height);
			y = (short)(y + lines * line_height);
		}
		visible_set_safe(line->widget, FALSE);
		visible_set_safe(line->label, FALSE);
		previous = (short)block->kind;
	}
	made_panel->lines_bottom = y;
}

/* a computer's prompt's width: as wide as its words, or its width */
static short tall_prompt_width(struct screen_tall *tall, struct menu_screen_block const *button)
{
	char label[MENU_SCREEN_MAXIMUM_TEXT];

	tall_text(tall, button->label, label, sizeof(label));
	if (tall->plates)
		return (short)MAX(TALL_FRAME_SLOT, tall_small_width(label) + 2 * TALL_FRAME_PAD + 2);
	return (short)MAX(button->width,
		TALL_PROMPT_TEXT_X + tall_prompt_end(button->key, label, FALSE) + TALL_PROMPT_RIGHT_ROOM);
}

/* whether a computer's prompt is at the bar's right end (side="right") */
static boolean tall_prompt_right(struct menu_screen_block const *button)
{
	return button->side && !strcmp(button->side, "right") && !ui_widget_port_touch_menus();
}

/* the bar's prompts laid out, those shown alone (shown: a bit of each
prompt's): the computer's one after another from the screen's margin, those
of side="right" (after the rest) ending at its right margin, those of one
key in one place, so that a prompt hidden by its if leaves no gap (the
lobby's CHANGE TEAM with the other actions at the right, whether INVITE
FRIENDS is there or not); a touchscreen's in a row from the left, BACK at
the right. On a wide screen each at the edge it is nearest, or laid out again
from the edges, each as wide as the controller's pictures need */
static void tall_bar_lay_out(struct screen_tall *tall, unsigned long shown)
{
	boolean touch = ui_widget_port_touch_menus() != 0;
	short margin = tall->plates ? TALL_FRAME_MARGIN : TALL_PROMPT_MARGIN;
	short x = touch ? TOUCH_MARGIN : margin, place;
	short slot_x[TALL_MAXIMUM_PROMPTS], widths[TALL_MAXIMUM_PROMPTS], grown[TALL_MAXIMUM_PROMPTS];
	struct screen_prompt *prompts[TALL_MAXIMUM_PROMPTS];
	boolean on_left[TALL_MAXIMUM_PROMPTS];
	short right_width = 0;
	char const *previous_key = NULL;
	long index, count = 0;
	boolean any_grown = FALSE, right_begun = FALSE;

	tall->bar_shown = shown;
	/* (the right end's room: its prompts', and the gaps between them) */
	for (index = 0; index < tall->prompt_count; index++)
	{
		struct screen_prompt const *prompt = &tall->prompts[index];

		if (!(shown & (1UL << index)))
			continue;
		if (tall_prompt_right(prompt->block) && !(previous_key && !strcmp(previous_key, prompt->key)))
			right_width = (short)(right_width + (right_width ? TALL_PROMPT_GAP : 0) + prompt->width);
		previous_key = prompt->key;
	}
	previous_key = NULL;
	for (index = 0; index < tall->prompt_count; index++)
	{
		struct screen_prompt *prompt = &tall->prompts[index];
		struct screen_box *box = tall_box_of(tall, prompt->widget);
		boolean shared;

		if (!(shown & (1UL << index)))
			continue;
		/* (a button of the key before's shares its place: shown one at a
		time, by their ifs) */
		shared = previous_key && !strcmp(previous_key, prompt->key);
		/* (the right end's first: from where they end at the right margin) */
		if (tall_prompt_right(prompt->block) && !right_begun)
		{
			right_begun = TRUE;
			x = (short)MAX(x, 640 - margin - right_width);
			shared = FALSE;
		}
		place = shared && count ? slot_x[count - 1] : x;
		if (touch && !strcmp(prompt->key, "back"))
			place = (short)(640 - TOUCH_MARGIN - prompt->width);
		prompts[count] = prompt;
		slot_x[count] = place;
		widths[count] = prompt->width;
		grown[count] = prompt->grown;
		any_grown |= prompt->grown > prompt->width;
		if (box)
		{
			box->x = place;
			box->dw = 0;
		}
		if (!shared)
			x = (short)(x + prompt->width + (touch ? TOUCH_PROMPT_GAP : TALL_PROMPT_GAP));
		previous_key = prompt->key;
		count++;
	}
	for (index = 0; index < count; index++)
	{
		struct screen_box *box = tall_box_of(tall, prompts[index]->widget);

		/* (side="right"'s at the right edge, wherever their place; on a
		touchscreen, BACK at the right edge, the rest in a row from the
		left) */
		on_left[index] = touch ? strcmp(prompts[index]->key, "back") != 0 :
			slot_x[index] + widths[index] / 2 < 320 && !tall_prompt_right(prompts[index]->block);
		if (!box)
			continue;
		box->centred = TRUE;
		box->dx = (short)(on_left[index] ? -106 : 106);
	}
	if (any_grown)
	{
		short cursor = (short)(slot_x[0] - 106);
		short right_end = 0;

		/* (the left ones from the left edge, the right ones from the right) */
		for (index = 0; index < count; index++)
		{
			short slot_grown = 0;
			long other;

			if (index && slot_x[index] == slot_x[index - 1])
				continue;
			if (!on_left[index])
				continue;
			for (other = index; other < count && slot_x[other] == slot_x[index]; other++)
				slot_grown = (short)MAX(slot_grown, grown[other]);
			for (other = index; other < count && slot_x[other] == slot_x[index]; other++)
			{
				struct screen_box *box = tall_box_of(tall, prompts[other]->widget);

				if (box)
				{
					box->dx = (short)(cursor - slot_x[other]);
					box->dw = (short)(grown[other] - widths[other]);
				}
			}
			cursor = (short)(cursor + slot_grown + TALL_PROMPT_GAP);
		}
		for (index = 0; index < count; index++)
		{
			long other;
			short most = 0;

			if (on_left[index])
				continue;
			for (other = 0; other < count; other++)
			{
				if (slot_x[other] == slot_x[index])
					most = (short)MAX(most, widths[other]);
			}
			right_end = (short)MAX(right_end, slot_x[index] + most);
		}
		cursor = (short)(right_end + 106);
		for (place = (short)(count - 1); place >= 0; place--)
		{
			short slot_grown = 0;
			long other;

			if (on_left[place] || (place && slot_x[place] == slot_x[place - 1]))
				continue;
			for (other = place; other < count && slot_x[other] == slot_x[place]; other++)
				slot_grown = (short)MAX(slot_grown, grown[other]);
			cursor = (short)(cursor - slot_grown);
			for (other = place; other < count && slot_x[other] == slot_x[place]; other++)
			{
				struct screen_box *box = tall_box_of(tall, prompts[other]->widget);

				if (box)
				{
					box->dx = (short)(cursor - slot_x[other]);
					box->dw = (short)(grown[other] - widths[other]);
				}
			}
			cursor = (short)(cursor - TALL_PROMPT_GAP);
		}
	}
	/* port: (a list pop-up's (M7 item 15): its buttons side by side in the
	middle, under its rows, as wide at every shape so as to stay there) */
	if (tall->listing && !touch)
	{
		short total = 0;

		for (index = 0; index < count; index++)
			total = (short)(total + (index ? TALL_PROMPT_GAP : 0) + widths[index]);
		tall->list_buttons = total;
		place = (short)(320 - total / 2);
		for (index = 0; index < count; index++)
		{
			struct screen_box *box = tall_box_of(tall, prompts[index]->widget);

			if (box)
			{
				box->x = place;
				box->dx = 0;
				box->dw = 0;
				box->centred = TRUE;
			}
			place = (short)(place + widths[index] + TALL_PROMPT_GAP);
		}
	}
}

/* the shown prompts of the bar now (a bit of each), and laid out again as
they change */
static void tall_bar_arrange(struct screen_tall *tall)
{
	unsigned long shown = 0;
	long index;

	for (index = 0; tall->bar && index < tall->prompt_count; index++)
	{
		if (tall->prompts[index].widget && !tall->prompts[index].block->key_only &&
			tall_shown(tall, tall->prompts[index].block))
			shown |= 1UL << index;
	}
	if (tall->bar && shown != tall->bar_shown)
		tall_bar_lay_out(tall, shown);
}

/* the bar: its buttons as prompts (the computer's, each as wide as its
words or its width; a touchscreen's, its buttons), laid out by
tall_bar_lay_out */
static void tall_build_bar(struct screen_tall *tall, struct menu_screen const *file, long bar_index)
{
	boolean touch = ui_widget_port_touch_menus() != 0;
	short y = touch ? TOUCH_BAR_Y : tall->listing ? (short)(tall->list_bottom + TALL_LIST_BAR_GAP) :
		(short)(TALL_BAR_Y - tall->lift);
	long index, count = 0, last_right = NONE;

	/* (a list pop-up's: under its rows, in its box) */
	if (tall->listing && !touch)
		tall->list_foot = (short)(y + PROMPT_TOP + TALL_PROMPT_HEIGHT);
	tall->bar = tall_add(tall, tall->body, tall_tag(touch ? "bar" : "prompts"), 0, y, 0, 0, 0, touch ? TOUCH_TAP : 0);
	if (!tall->bar)
		return;
	for (index = 0; index < file->block_count && count < TALL_MAXIMUM_PROMPTS; index++)
	{
		struct menu_screen_block const *button = &file->blocks[index];
		struct screen_prompt *prompt = &tall->prompts[count];
		char label[MENU_SCREEN_MAXIMUM_TEXT];
		short width;

		if (button->kind != MENU_SCREEN_BUTTON || button->parent != bar_index || !menu_screen_when(button->when))
			continue;
		tall_text(tall, button->label, label, sizeof(label));
		if (touch)
			width = button->touch_width ? button->touch_width : !strcmp(button->key, "back") ? TOUCH_BACK_WIDTH :
				TOUCH_PROMPT_WIDTH;
		else
			width = tall_prompt_width(tall, button);
		prompt->width = width;
		/* (with the controller's pictures, wider on the Steam Deck's 16:10
		and on: port_settings.py's prompts_wide) */
		{
			short controller = (short)(TALL_PROMPT_TEXT_X + tall_prompt_end(button->key, label, TRUE) +
				TALL_PROMPT_RIGHT_ROOM);

			prompt->grown = width;
			if (!touch && controller > width)
			{
				double deck = (768.0 - 640.0) / 212.0;
				long extra = (long)((controller - width) / deck);

				if ((double)extra < (controller - width) / deck)
					extra++;
				prompt->grown = (short)(width + extra);
			}
		}
		prompt->block = button;
		snprintf(prompt->key, sizeof(prompt->key), "%s", button->key);
		prompt->widget = tall_add(tall, tall->bar, tall_tag(touch ? "touch_button" : tall->plates ? "prompt_plate" :
			"prompt_spread"), 0,
			(short)(y + (touch ? 0 : PROMPT_TOP)), 0, 0, width, 0);
		tall_box_picture(tall, prompt->widget, touch ? "main_menu/parts/touch_button_%dx%d" :
			"main_menu/parts/item_%dx%d", width, touch ? TOUCH_TAP : TALL_PROMPT_HEIGHT);
		if (button->action)
			tall_target(tall, prompt->widget, _target_button, NONE, button->action);
		if (tall_prompt_right(button) && !button->key_only)
			last_right = count;
		count++;
	}
	tall->prompt_count = count;
	/* (the bar's focus on its first, as a list's: A on the bar presses it;
	on the right end's last, the action, where BACK is at the left) */
	if (count)
		tall->bar->focused_child = tall->prompts[last_right != NONE ? last_right : 0].widget;
	/* (laid out with them all, then again by those shown each frame) */
	tall_bar_lay_out(tall, (1UL << count) - 1);
}

/* a chat: its panel across the table's foot, its lines (each its name,
then its words after it), the line typed's place (the focus steps to it: A,
a click or a tap its do), and the layer its on-screen keyboard is drawn on */
static void tall_build_chat(struct screen_tall *tall)
{
	boolean touch = ui_widget_port_touch_menus() != 0;
	short width = touch ? TOUCH_TABLE_WIDTH : TALL_TABLE_WIDTH;
	short bottom = touch ? TOUCH_ROWS_BOTTOM : (short)(TALL_ROWS_BOTTOM - tall->lift);
	short top = (short)(bottom - tall->chat_height), y;
	short line_height = touch ? TOUCH_CHAT_LINE : TALL_CHAT_LINE;
	short input_height = touch ? TOUCH_CHAT_INPUT : TALL_CHAT_INPUT;
	short line;

	tall->chat_panel = tall_add(tall, tall->owner, tall_tag("chat"), TALL_TABLE_X, top, -106, TALL_TABLE_GROW, width,
		tall->chat_height);
	tall_box_picture(tall, tall->chat_panel, "main_menu/parts/panel_%dx%d", width, tall->chat_height);
	y = (short)(top + TALL_CHAT_INSET);
	for (line = 0; line < tall->chat->lines && line < TALL_MAXIMUM_CHAT_LINES; line++)
	{
		tall->chat_names[line] = tall_add(tall, tall->owner, tall_tag("chat_name"), TALL_TABLE_X + 2 * TALL_CHAT_INSET,
			y, -106, 0, 0, line_height);
		tall->chat_texts[line] = tall_add(tall, tall->owner, tall_tag("chat_text"), TALL_TABLE_X + 2 * TALL_CHAT_INSET,
			y, -106, TALL_TABLE_GROW, (short)(width - 4 * TALL_CHAT_INSET), line_height);
		visible_set_safe(tall->chat_names[line], FALSE);
		visible_set_safe(tall->chat_texts[line], FALSE);
		y = (short)(y + line_height);
	}
	tall->chat_input = tall_add(tall, tall->body, tall_tag(touch ? "chat_input_touch" : "chat_input"),
		TALL_TABLE_X + TALL_CHAT_INSET, (short)(bottom - TALL_CHAT_INSET - input_height), -106, TALL_TABLE_GROW,
		(short)(width - 2 * TALL_CHAT_INSET), input_height);
	tall_box_picture(tall, tall->chat_input, "main_menu/parts/item_%dx%d", (short)(width - 2 * TALL_CHAT_INSET),
		input_height);
	tall_target(tall, tall->chat_input, _target_chat, NONE, tall->chat->action);
}

/* the screen made: the tall layout's blocks in their places */
static boolean tall_build(struct screen_open *open, struct menu_screen const *screen)
{
	struct widget_instance *widget = open->widget;
	struct screen_tall *tall = NULL;
	long index, table_index = NONE, open_index = open - screens.open;

	for (index = 0; index < NUMBEROF(tall_storage) && !tall; index++)
	{
		long other;
		boolean used = FALSE;

		for (other = 0; other < SCREEN_MAXIMUM_OPEN; other++)
			used |= other != open_index && tall_screens[other] == &tall_storage[index];
		if (!used)
			tall = &tall_storage[index];
	}
	if (!tall)
		return FALSE;
	/* (a search typed into ends with the screen it was on) */
	if (pc_menu_text_field_editing(NULL))
		pc_menu_text_field_end(TRUE);
	memset(tall, 0, sizeof(*tall));
	tall->values.local_player_index = widget->local_player_index;
	tall->search_editing = NONE;
	tall_screens[open_index] = tall;
	widget->focused_child = NULL;
	while (widget->child)
		ui_widget_delete(widget->child);
	open->list = NULL;
	open->item_count = 0;
	open->prompt_count = 0;
	open->header = NULL;
	open->spartan_count = 0;
	tall->panel_shown = NONE;
	tall->lineup_spartan = NONE;
	/* (the tall layout's background, its band's and footer's lines, where
	the screen it takes the place of has none of its own (Select Profile's,
	whose generated screen's was its inner screen's); or in place of that
	screen's own where the file asks for it (Profile Color's, whose
	generated screen's is the PC version's gradient, its band's line lower:
	drawn over it, both lines would show); or CE's band, background="ce"
	(GOAT H1's Settings: TALL_CE_BAND_DROP; on a touchscreen the tall
	layout's) */
	tall->drop = screen->tall_background == MENU_SCREEN_BACKGROUND_CE && !ui_widget_port_touch_menus() ?
		TALL_CE_BAND_DROP : 0;
	tall->lift = tall->drop ? TALL_CE_FOOT_LIFT : 0;
	if (screen->tall_background)
		menu_tags_background_set(widget->definition_tag_index, tall_tag(tall->drop ? "background_ce" : "background"));
	if (menu_tags_background(widget->definition_tag_index) == NONE)
		tall_add(tall, widget, tall_tag(tall->drop ? "background_ce" : "background"), 0, 0, 0, 0, 0, 0);
	/* (the parts that take no focus are the screen's, the rest the body's,
	in the order the focus steps through them) */
	tall->owner = tall_add(tall, widget, tall_tag("layer"), 0, 0, 0, 0, 0, 0);
	tall->body = tall_add(tall, widget, tall_tag("body"), 0, 0, 0, 0, 0, 0);
	if (!tall->owner || !tall->body)
		return FALSE;
	/* (its chat first found: the table ends over it) */
	for (index = 0; index < screen->block_count; index++)
	{
		struct menu_screen_block const *block = &screen->blocks[index];
		long source;

		if (block->kind != MENU_SCREEN_CHAT || !menu_screen_when(block->when))
			continue;
		for (source = 0; source < NUMBEROF(screen_chat_names); source++)
		{
			if (block->source && !strcmp(block->source, screen_chat_names[source]))
				tall->chat_source = screen_chats[source];
		}
		tall->chat = block;
		tall->chat_height = (short)(2 * TALL_CHAT_INSET + MIN(block->lines, TALL_MAXIMUM_CHAT_LINES) *
			(ui_widget_port_touch_menus() ? TOUCH_CHAT_LINE : TALL_CHAT_LINE) +
			(ui_widget_port_touch_menus() ? TOUCH_CHAT_INPUT : TALL_CHAT_INPUT) + 2);
	}
	/* (its own <spartan> first found, over a table of lanes: the lanes begin
	under it) */
	for (index = 0; index < screen->block_count; index++)
	{
		struct menu_screen_block const *block = &screen->blocks[index];

		if (block->kind == MENU_SCREEN_SPARTAN && block->parent < 0 && menu_screen_when(block->when))
		{
			tall->lineup_height = (short)MIN(ui_widget_port_touch_menus() ? block->touch_box_height : block->box_height,
				TALL_LINEUP_MOST);
		}
		if (block->kind == MENU_SCREEN_TABLE && block->lanes < 2)
			tall->lineup_height = 0;
	}
	for (index = 0; index < screen->block_count; index++)
	{
		struct menu_screen_block const *block = &screen->blocks[index];

		if (block->parent >= 0)
			continue;
		switch (block->kind)
		{
		case MENU_SCREEN_HEADER:
		{
			char label[MENU_SCREEN_MAXIMUM_TEXT];

			open->header = screen_widget_add(widget, screens.header_text_tag, 0, tall->drop);
			open->header_picture = NONE;
			tall_text(tall, block->label, label, sizeof(label));
			tall_text_set(open->header, label);
			tall->title = open->header;
			snprintf(tall->title_text, sizeof(tall->title_text), "%s", label);
			tall_build_header(tall, widget, screen, index);
			break;
		}
		case MENU_SCREEN_TABS:
			if (menu_screen_when(block->when))
				tall_build_tabs(tall, widget, screen, index);
			break;
		case MENU_SCREEN_SEARCH:
			tall_build_search(tall, block, NULL);
			break;
		case MENU_SCREEN_TABLE:
			table_index = index;
			tall_build_table(tall, screen, index);
			break;
		case MENU_SCREEN_PANEL:
			tall_build_panel(tall, open, screen, index);
			break;
		case MENU_SCREEN_SPARTAN:
		{
			/* (the lineup: as wide as the table, its Spartans drawn where its
			widget is, under the body) */
			boolean touch = ui_widget_port_touch_menus() != 0;
			short table_width = touch ? TOUCH_TABLE_WIDTH : TALL_TABLE_WIDTH;

			if (!tall->lineup_height || !menu_screen_when(block->when))
				break;
			tall->lineup = tall_add(tall, tall->owner, screens.spartan_tag, TALL_TABLE_X, tall_lanes_base(tall), -106,
				TALL_TABLE_GROW, table_width, tall->lineup_height);
			visible_set_safe(tall->lineup, FALSE);
			if (tall->lineup && screen_spartan_add(open, block, tall->lineup))
				tall->lineup_spartan = open->spartan_count - 1;
			/* (its places' names, over it: placed each frame under their
			Spartans) */
			if (tall->lineup_spartan != NONE && block->names)
			{
				short place;

				tall->lineup_names_binding = block->names;
				for (place = 0; place < MAXIMUM_MENU_SPARTAN_PLACES; place++)
				{
					tall->lineup_names[place] = tall_add(tall, tall->owner, tall_tag("lineup_name"), TALL_TABLE_X,
						tall_lanes_base(tall), 0, 0, 0, TALL_LINEUP_NAME);
					visible_set_safe(tall->lineup_names[place], FALSE);
				}
			}
			break;
		}
		}
	}
	/* (the chat's line typed after the panel's, the table's button, the bar
last) */
	if (tall->chat)
		tall_build_chat(tall);
	if (table_index != NONE)
		tall_build_table_button(tall, screen, table_index);
	for (index = 0; index < screen->block_count; index++)
	{
		if (screen->blocks[index].kind == MENU_SCREEN_BUTTONS)
			tall_build_bar(tall, screen, index);
	}
	/* (the chat's on-screen keyboard's layer, over everything) */
	if (tall->chat)
		tall->chat_keyboard = tall_add(tall, widget, tall_tag("layer"), 0, 0, 0, 0, 0, 0);
	/* (the focus: the tabs, else the first row; the rows' source then
	moves it) */
	widget->focused_child = tall->body;
	tall->body->focused_child = tall->strip ? tall->strip : tall->rows[0].row;
	if (tall->strip && tall->tab_count)
		tall->strip->focused_child = tall->tab_widgets[0];
	if (tall->titles)
		tall->titles->focused_child = tall->titles->child;
	for (index = 0; index < tall->search_count; index++)
	{
		if (tall->searches[index].list && !tall->searches[index].list->focused_child)
			tall->searches[index].list->focused_child = tall->searches[index].icon;
	}
	snprintf(open->back, sizeof(open->back), "%s", screen->back ? screen->back : "");
	snprintf(open->start, sizeof(open->start), "%s", screen->start ? screen->start : "");
	open->generation = menu_screens_generation(screen->name);
	return TRUE;
}

/* ---------- each frame */

/* a list's focus on its child (its index chosen too) */
static void tall_focus(struct widget_instance *list, struct widget_instance *child)
{
	struct widget_instance *each;
	short index = 0;

	for (each = list ? list->child : NULL; each; each = each->next, index++)
	{
		if (each == child)
		{
			list->focused_child = child;
			list->parameters.list.selected_index = index;
			return;
		}
	}
}

/* a bar's focus off a button hidden: on its first one shown */
static void tall_focus_off_hidden(struct widget_instance *bar)
{
	struct widget_instance *child;

	if (!bar || !bar->focused_child || bar->focused_child->visible)
		return;
	for (child = bar->child; child; child = child->next)
	{
		if (child->visible)
		{
			tall_focus(bar, child);
			return;
		}
	}
}

/* the boxes moved and grown for the layout now */
static void tall_place(struct screen_tall *tall, struct widget_instance *screen)
{
	long index;

	for (index = 0; index < tall->box_count; index++)
	{
		struct screen_box *box = &tall->boxes[index];
		struct screen_box const *parent = box->parent != NONE ? &tall->boxes[box->parent] : NULL;

		box->at_x = (short)(box->x + tall_wide(box->dx, box->dw != 0, box->centred));
		box->at_y = box->y;
		box->widget->horizontal_offset = (short)(box->at_x - (parent ? parent->at_x : 0));
		box->widget->vertical_offset = (short)(box->at_y - (parent ? parent->at_y : 0));
	}
}

/* a box's width now (its growth too) */
static short tall_width(struct screen_tall *tall, struct widget_instance *widget)
{
	struct screen_box *box = tall_box_of(tall, widget);
	short width;

	if (!box)
		return 0;
	width = box->width;
	if (!width)
		ui_widget_port_text_box_font(widget, &width);
	return (short)(width + tall_wide(box->dw, TRUE, box->centred));
}

static void tall_color(struct screen_tall *tall, struct widget_instance *widget, unsigned long color)
{
	struct screen_box *box = tall_box_of(tall, widget);

	if (box)
		box->color = color;
}

static void tall_utf16(char const *utf8, unsigned short *text, long size)
{
	halo_menus_utf16(utf8, text, size);
}

/* the tabs: the current one framed and white, the one with the focus
outlined (a tab chosen by a key takes the strip's focus) */
/* whether a word is one of words (each after a space, or the first) */
static boolean tall_word_in(char const *words, char const *word)
{
	unsigned long length = word ? strlen(word) : 0;
	char const *at = words;

	while (length && (at = strstr(at, word)) != NULL)
	{
		if ((at == words || at[-1] == ' ') && (at[length] == 0 || at[length] == ' '))
			return TRUE;
		at += length;
	}
	return FALSE;
}

/* port: the wheel's notches (+ down) at a place: over the tabs of a table
scrolling by the pixel, the strip moved along by a tab a notch, the tab
shown as it was (TRUE: taken) */
static boolean tall_tabs_window(struct screen_tall *tall, short *from, short *to);

/* port: (M7 items 1, 7, 9, 14 and 16: where the pointer is, in the boxes'
units, menu_screen_pointer_rests's; over a box only while the pointer moved
the focus last, not the keyboard or a controller) */
static boolean tall_pointer_known;
static short tall_pointer_x, tall_pointer_y;

/* port: (the follow-up after B4: the click that opens or closes a screen
or a list pop-up is not also a pointer over the screen then on top) the
screen on top, as the pointer last saw it: where the pointer was when it
came on top, and whether it has since moved 4 units or more from there;
until it has, the pointer takes no row of it, by hovering or as the cursor
(menu_screen_pointer_rests) */
static struct widget_instance const *tall_pointer_top;
static boolean tall_pointer_moved_since_top;
static short tall_pointer_top_x, tall_pointer_top_y;

/* (a screen on top: if it is new there, the pointer's place as last read,
before any move of this frame, is where it came on top; every frame, from the
view's update, not only on the pointer's events) */
static void tall_pointer_top_seen(struct widget_instance const *top)
{
	if (top == tall_pointer_top)
		return;
	tall_pointer_top = top;
	tall_pointer_moved_since_top = FALSE;
	tall_pointer_top_x = tall_pointer_x;
	tall_pointer_top_y = tall_pointer_y;
}

/* (the pointer read at a place: moved from where the screen came on top?) */
static void tall_pointer_top_moved(short x, short y)
{
	long dx = x - tall_pointer_top_x;
	long dy = y - tall_pointer_top_y;

	if (dx * dx + dy * dy >= 16)
		tall_pointer_moved_since_top = TRUE;
}

/* port: (whether a list pop-up of another tall screen is open over this
one: the rows under a pop-up take no pointer) */
static boolean tall_under_listing(struct screen_tall const *tall)
{
	long index;

	for (index = 0; index < SCREEN_MAXIMUM_OPEN; index++)
	{
		if (tall_screens[index] && tall_screens[index] != tall && tall_screens[index]->listing)
			return TRUE;
	}
	return FALSE;
}

static boolean tall_pointer_over(struct screen_tall const *tall, real x0, real y0, real x1, real y1)
{
	return tall_pointer_known && tall_pointer_moved_since_top && ui_widget_port_pointer_focused() && !tall_under_listing(tall) && (real)tall_pointer_x >= x0 &&
		(real)tall_pointer_x < x1 && (real)tall_pointer_y >= y0 && (real)tall_pointer_y < y1;
}

/* port: the band's detail's words' width (right of its box), 0 while it
has none or a click on it does nothing (user 2026-11-24 item 22) */
static real tall_detail_words(struct screen_tall *tall)
{
	struct widget_instance *detail = tall->detail;

	if (!detail || detail->disabled || !detail->visible || !detail->parameters.text_box.text)
		return 0.0f;
	return (real)pc_menu_text_width(detail, (unsigned short const *)detail->parameters.text_box.text);
}

/* port: whether the pointer is over the band's detail's chevron and words
(its frame's place; user 2026-11-24 item 22) */
static boolean tall_detail_over(struct screen_tall *tall)
{
	struct screen_box const *box = tall->detail ? tall_box_of(tall, tall->detail) : NULL;
	real words = tall_detail_words(tall), right, top;

	if (!box || words <= 0.0f)
		return FALSE;
	right = (real)(box->at_x + tall_width(tall, tall->detail));
	top = (real)box->at_y + (TALL_DETAIL_HEIGHT - TALL_FRAME_HEIGHT) * 0.5f;
	return tall_pointer_over(tall, right - words - TALL_DETAIL_CHEVRON_GAP - TALL_DETAIL_CHEVRON_WIDTH -
		TALL_DETAIL_FRAME_PAD, top, right + TALL_DETAIL_FRAME_PAD, top + TALL_FRAME_HEIGHT);
}

/* port: the band's detail's View key's cap, while a click on the detail
opens something and the pointer does not have the menus (with it, the
chevron: tall_detail_draw): the key the footer's prompts name, the
keyboard's F1 or the pad's View (hud_key_prompts.c's cap of its name), in
a text of its own drawn from its left, ending where the detail's words
begin, as far from them as a cap is from the words after it
(hud_key_prompt_cap_advance); user 2026-11-24 item 22 */
static void tall_detail_key_frame(struct screen_tall *tall)
{
	struct widget_instance *key = tall->detail_key;
	struct screen_box *box = tall_box_of(tall, key), *detail = tall_box_of(tall, tall->detail);
	real words = tall_detail_words(tall);
	unsigned short name[16];
	short advance;

	if (!key || !box || !detail)
		return;
	key->visible = words > 0.0f && !tall->detail->disabled && !ui_widget_port_pointer_focused();
	if (!key->visible)
		return;
	tall_utf16(halo_keyboard_prompts() ? tall_keyboard_key("view") :
		hud_key_prompt_back_name(controller_button_style_family(controller_button_style_for_port(0))), name,
		NUMBEROF(name));
	advance = hud_key_prompt_cap_advance(0, pc_menu_text_width(key, name));
	box->x = (short)(detail->x + tall_width(tall, tall->detail) - (short)(words + 0.5f) - advance);
	box->at_x = (short)(box->x + (detail->at_x - detail->x));
	key->horizontal_offset = box->at_x;
}

static boolean tall_tabs_wheel(struct screen_tall *tall, long notches, short x, short y)
{
	short left = 0, right = 0, top = 0;
	boolean any = FALSE;
	long index;

	if (!tall->scrolls || !tall->strip || !tall->strip->visible)
		return FALSE;
	for (index = 0; index < tall->tab_count; index++)
	{
		struct screen_box *box = tall_box_of(tall, tall->tab_widgets[index]);

		if (!box || !tall->tab_widgets[index]->visible)
			continue;
		if (!any || box->at_x < left)
			left = box->at_x;
		if (!any || box->at_x + tall_width(tall, tall->tab_widgets[index]) > right)
			right = (short)(box->at_x + tall_width(tall, tall->tab_widgets[index]));
		top = box->at_y;
		any = TRUE;
	}
	/* (gliding: no further than the keys, where the tabs are cut) */
	{
		short from, to;

		if (any && tall_tabs_window(tall, &from, &to))
		{
			left = MAX(left, from);
			right = MIN(right, to);
		}
	}
	if (!any || x < left || x >= right || y < top || y >= top + TALL_TAB_HEIGHT)
		return FALSE;
	if (tall->tab_count > tall->tab_fit && tall->tab_fit > 0)
		tall->tab_first = (short)PIN(tall->tab_first + notches, 0, tall->tab_count - tall->tab_fit);
	return TRUE;
}

/* port: (M7 items 5 and 6: folders each as wide as its words, a pad each
side, the dot's room more while marked (goat_tab_width); all of them spread
over the room between the keys where they fit, the gaps alike; else side by
side, from tab_first's, along to keep the one kept (and one beside it each
side) in sight, gliding by the unit with a table scrolling by the pixel (cut
between the keys, tall_tabs_cut), else only whole ones shown. tab_fit: the
count from the last first on, as the wheel and the keys step them) */
static void tall_folders_layout(struct screen_tall *tall, short keep)
{
	long room = (long)(SCREEN_WIDTH - 2 * TALL_TABS_X) + tall_wide(106, FALSE, TRUE) - tall_wide(-106, FALSE, TRUE);
	long total = 0, index, last_first, start;
	real spread = 0.0f, along = 0.0f, offset;
	short count = tall->tab_count;

	long shown_count = 0;

	if (count <= 0)
		return;
	/* (a hidden tab: no room, no gap, at the next one's place) */
	for (index = 0; index < count; index++)
	{
		tall->tab_span[index] = tall->tab_hidden[index] ? 0 : goat_tab_width(tall->tab_words[index],
			tall->tab_marked[index], TALL_FOLDER_PAD, TALL_FOLDER_DOT_ROOM);
		if (tall->tab_hidden[index])
			continue;
		total += tall->tab_span[index] + (shown_count ? TALL_FOLDER_TAB_GAP : 0);
		shown_count++;
	}
	if (total <= room && shown_count > 1)
		spread = (real)(room - total) / (real)(shown_count - 1);
	total = 0;
	for (index = 0; index < count; index++)
	{
		tall->tab_along[index] = (long)(along + 0.5f);
		if (tall->tab_hidden[index])
			continue;
		total = tall->tab_along[index] + tall->tab_span[index];
		along += (real)(tall->tab_span[index] + TALL_FOLDER_TAB_GAP) + spread;
	}
	for (last_first = 0; last_first < count - 1 && total - tall->tab_along[last_first] > room; last_first++)
		;
	tall->tab_fit = (short)(count - last_first);
	/* (where showing from a tab starts: its own place, the last tabs' right
	at the room's right at most) */
#define TALL_FOLDERS_START(first) MIN(tall->tab_along[first], MAX(total - room, 0))
	if (keep != NONE && last_first > 0)
	{
		short before = (short)MAX(keep - 1, 0), after = (short)MIN(keep + 1, count - 1);

		if (tall->tab_first > before)
			tall->tab_first = before;
		while (tall->tab_first < after && tall->tab_along[after] + tall->tab_span[after] -
			TALL_FOLDERS_START(tall->tab_first) > room)
			tall->tab_first++;
	}
	tall->tab_first = (short)PIN(tall->tab_first, 0, last_first);
	start = TALL_FOLDERS_START(tall->tab_first);
#undef TALL_FOLDERS_START
	{
		unsigned long now = ui_widget_port_milliseconds();
		boolean glides = tall->scrolls && tall->tab_glide_at;

		tall->tab_glide.target = (float)start;
		if (!glides)
			tall->tab_glide.offset = tall->tab_glide.target;
		menu_scroll_tick(&tall->tab_glide, glides ? (long)MIN(now - tall->tab_glide_at, 1000UL) : 0,
			!glides || !config_boolean("display.menu_smooth_scroll"));
		tall->tab_glide_at = now;
	}
	offset = tall->scrolls ? (real)tall->tab_glide.offset : (real)start;
	for (index = 0; index < count; index++)
	{
		struct screen_box *box = tall_box_of(tall, tall->tab_widgets[index]);
		real x = (real)tall->tab_along[index] - offset;
		boolean in = tall->scrolls ? x + (real)tall->tab_span[index] > 0.0f && x < (real)room :
			x > -0.5f && x + (real)tall->tab_span[index] < (real)room + 0.5f;

		tall->tab_widgets[index]->visible = in && !tall->tab_hidden[index];
		if (!box)
			continue;
		box->x = (short)(TALL_TABS_X + (x < 0 ? -(long)(-x + 0.5f) : (long)(x + 0.5f)));
		box->dx = -106;
		/* (its dot's room in its box too: a click on the dot is on the tab) */
		box->width = tall->tab_span[index];
	}
}

static void tall_tabs_frame(struct screen_tall *tall)
{
	char current[MENU_SCREEN_MAXIMUM_TEXT];
	short shown = NONE, kept = NONE;
	boolean strip_focused;
	long index;

	if (!tall->strip)
		return;
	tall->strip->visible = tall_shown(tall, tall->tabs);
	visible_set_safe(tall->tab_keys[0], tall->strip->visible);
	visible_set_safe(tall->tab_keys[1], tall->strip->visible);
	tall_binding(tall, tall->tabs->value, current, sizeof(current));
	for (index = 0; index < tall->tab_count; index++)
	{
		tall->tab_hidden[index] = !tall_shown(tall, tall->tab_blocks[index]);
		if (tall->tab_blocks[index]->id && !strcmp(tall->tab_blocks[index]->id, current))
			shown = (short)index;
	}
	if (shown != NONE && shown != tall->tab_shown)
		tall_focus(tall->strip, tall->tab_widgets[shown]);
	tall->tab_shown = shown;
	strip_focused = tall->body->focused_child == tall->strip;
	/* (folders': each one marked, and its words' width) */
	if (tall->folders)
	{
		char marked[MENU_SCREEN_MAXIMUM_TEXT], label[MENU_SCREEN_MAXIMUM_TEXT];
		unsigned short wide[MENU_SCREEN_MAXIMUM_TEXT];

		tall_binding(tall, tall->tabs->marked, marked, sizeof(marked));
		for (index = 0; index < tall->tab_count; index++)
		{
			tall->tab_marked[index] = tall_word_in(marked, tall->tab_blocks[index]->id);
			tall_text(tall, tall->tab_blocks[index]->label, label, sizeof(label));
			tall_utf16(label, wide, MENU_SCREEN_MAXIMUM_TEXT);
			tall->tab_words[index] = pc_menu_text_width(tall->tab_widgets[index], wide);
		}
	}
	/* (more than fit: as many as fit, from the first shown, each in its
	place; moved along to keep the one focused, else the current one, with
	a tab beside it each side where there is one, so that a click on the
	last shown brings the next into sight) */
	if (tall->folders || (tall->tab_count > tall->tab_fit && tall->tab_fit > 0))
	{
		short keep = shown;

		for (index = 0; strip_focused && index < tall->tab_count; index++)
		{
			if (tall->tab_widgets[index] == tall->strip->focused_child)
				keep = (short)index;
		}
		/* port: (a table scrolling by the pixel: kept only as the tab shown
		changes or the keyboard or a controller moves the focus along) */
		if (tall->scrolls)
		{
			short focus_index = NONE;

			for (index = 0; strip_focused && index < tall->tab_count; index++)
			{
				if (tall->tab_widgets[index] == tall->strip->focused_child)
					focus_index = (short)index;
			}
			if (shown != tall->tab_kept)
				keep = shown;
			else if (focus_index != NONE && focus_index != tall->tab_focus_kept && !ui_widget_port_pointer_focused())
				keep = focus_index;
			else
				keep = NONE;
			tall->tab_kept = shown;
			tall->tab_focus_kept = focus_index;
		}
		kept = keep;
		if (tall->folders)
			tall_folders_layout(tall, keep);
	}
	if (!tall->folders && tall->tab_count > tall->tab_fit && tall->tab_fit > 0)
	{
		boolean touch = ui_widget_port_touch_menus() != 0;
		short keep = kept, beside = (short)(tall->tab_fit > 2 ? 1 : 0);

		if (keep != NONE)
			tall->tab_first = (short)PIN(tall->tab_first, keep - tall->tab_fit + 1 + beside, keep - beside);
		tall->tab_first = (short)PIN(tall->tab_first, 0, tall->tab_count - tall->tab_fit);
		/* port: (M6 item 10: a table scrolling by the pixel glides its tabs
		there, eased as its rows are (instant with reduced motion); the tabs
		part in sight are cut between the keys, tall_tabs_cut) */
		{
			unsigned long now = ui_widget_port_milliseconds();
			boolean glides = tall->scrolls && !touch && tall->tab_glide_at;

			tall->tab_glide.target = (float)tall->tab_first;
			if (!glides)
				tall->tab_glide.offset = tall->tab_glide.target;
			menu_scroll_tick(&tall->tab_glide, glides ? (long)MIN(now - tall->tab_glide_at, 1000UL) : 0,
				!glides || !config_boolean("display.menu_smooth_scroll"));
			tall->tab_glide_at = now;
		}
		for (index = 0; index < tall->tab_count; index++)
		{
			struct screen_box *box = tall_box_of(tall, tall->tab_widgets[index]);
			double slot = (double)index - (double)tall->tab_glide.offset;
			boolean in = slot > -1.0 && slot < (double)tall->tab_fit;

			tall->tab_widgets[index]->visible = in;
			if (!box || !in)
				continue;
			if (touch)
			{
				box->x = (short)(TOUCH_MARGIN + (index - tall->tab_first) * TOUCH_CHIP_STEP);
				box->dx = (short)(-106 + (index - tall->tab_first) * TOUCH_CHIP_GROW);
			}
			else
			{
				double exact = -106.0 + 212.0 * slot / (double)(tall->tab_fit > 1 ? tall->tab_fit - 1 : 1);
				double at = (double)TALL_TABS_X + slot * (double)TALL_TAB_STEP;

				box->x = (short)(at < 0 ? -(long)(-at + 0.5) : (long)(at + 0.5));
				box->dx = (short)(exact < 0 ? -(long)(-exact + 0.5) : (long)(exact + 0.5));
			}
		}
	}
	for (index = 0; index < tall->tab_count; index++)
	{
		struct widget_instance *tab = tall->tab_widgets[index];

		/* (the tab shown outlined while the tabs have the focus; else, with
		a controller's prompts, its words white alone, as the column sorted
		by, so that its outline is not taken for the focus on another
		block) */
		if (tall->tab_hidden[index])
			tab->visible = FALSE;
		tab->animation.current_frame_index = (short)((index == shown && (strip_focused || halo_keyboard_prompts() ||
			ui_widget_port_pointer_focused()) ? 2 : 0) + (strip_focused && tab == tall->strip->focused_child ? 1 : 0));
		/* (M6 items 2 and 11: every tab's words a colour of their own, so
		that the engine's focus colour, kept by the last tab the pointer
		touched, never greys one; a tab the pointer is over is not lit) */
		/* (M7 item 9: a folder the pointer is over white while it is, blue
		again as it leaves) */
		{
			struct screen_box const *box = tall_box_of(tall, tab);
			boolean over = tall->folders && box && tab->visible && tall_pointer_over(tall, (real)box->at_x, (real)box->at_y,
				(real)(box->at_x + tall_width(tall, tab)), (real)(box->at_y + TALL_TAB_HEIGHT));

			tall_color(tall, tab, index == shown || over || (tall->folders && strip_focused &&
				tab == tall->strip->focused_child && !ui_widget_port_pointer_focused()) ? 0xFFFFFFFFUL : tall->folders ?
				TALL_TAB_WORDS_BLUE : 0);
		}
	}
}

/* the columns' titles: the one sorted by white, its arrow after its words
(past the end of a title whose words end at its right), its way */
static void tall_titles_frame(struct screen_tall *tall)
{
	char sorted[MENU_SCREEN_MAXIMUM_TEXT];
	long index;

	tall_binding(tall, tall->table->value, sorted, sizeof(sorted));
	for (index = 0; index < tall->column_count; index++)
	{
		struct screen_column *column = &tall->columns[index];
		size_t length = column->block->id ? strlen(column->block->id) : 0;
		boolean current = length && !strncmp(sorted, column->block->id, length) &&
			(sorted[length] == ' ' || !sorted[length]);
		boolean down = current && strstr(sorted + length, "down") != NULL;
		short x;

		if (!column->title)
			continue;
		tall_color(tall, column->title, current ? 0xFFFFFFFFUL : 0);
		visible_set_safe(column->arrow_up, current && !down && column->title->visible);
		visible_set_safe(column->arrow_down, current && down && column->title->visible);
		if (column->block->right)
			x = (short)(column->title_width - TALL_ARROW_GAP);
		else
			x = pc_menu_text_width(column->title, column->title->parameters.text_box.text ?
				(unsigned short const *)column->title->parameters.text_box.text : NULL);
		tall_box_of(tall, column->arrow_up)->x = (short)(TALL_TABLE_X + column->title_x + x);
		tall_box_of(tall, column->arrow_down)->x = (short)(TALL_TABLE_X + column->title_x + x);
	}
}

/* the searches: each its glass (or bar), or its field and X while it has
words or is typed into (the words typed so far its value's, at once; the
field left, its words kept, once the d-pad or a click, not the pointer
passing, took the focus off it) */
static struct screen_tall *tall_search_screen;

static void tall_search_done(char const *text)
{
	struct screen_tall *tall = tall_search_screen;

	if (tall && tall->search_editing != NONE)
		screen_value_set(tall->searches[tall->search_editing].block->value, text);
	if (tall)
		tall->search_editing = NONE;
}

static boolean tall_search_editing(struct screen_tall *tall)
{
	if (tall->search_editing != NONE && !pc_menu_text_field_editing(tall->searches[tall->search_editing].field))
		tall->search_editing = NONE;
	return tall->search_editing != NONE;
}

static void tall_search_end(struct screen_tall *tall)
{
	if (tall_search_editing(tall))
		pc_menu_text_field_end(TRUE);
	tall->search_editing = NONE;
}

static void tall_search_begin(struct screen_tall *tall, short index)
{
	struct screen_search *search = &tall->searches[index];
	char words[MENU_SCREEN_MAXIMUM_TEXT];

	if (!tall_shown(tall, search->block))
		return;
	tall_search_end(tall);
	if (pc_menu_text_field_editing(NULL))
		pc_menu_text_field_end(FALSE);
	search->field->visible = TRUE;
	tall_focus(search->list, search->field);
	tall_focus(tall->body, search->list);
	tall_search_screen = tall;
	tall->search_editing = index;
	tall_binding(tall, search->block->value, words, sizeof(words));
	pc_menu_text_field_begin(search->field, words, 31, tall_search_done);
	ui_play_audio_feedback_sound(TALL_SOUND_FORWARD);
}

/* a search's words cleared (left if typed into), its glass with the focus
again if its field had it */
static void tall_search_clear(struct screen_tall *tall, short index)
{
	struct screen_search *search = &tall->searches[index];

	if (tall_search_editing(tall) && tall->search_editing == index)
	{
		pc_menu_text_field_end(FALSE);
		tall->search_editing = NONE;
	}
	screen_value_set(search->block->value, "");
	if (search->list && (search->list->focused_child == search->field || search->list->focused_child == search->clear))
	{
		search->icon->visible = TRUE;
		tall_focus(search->list, search->icon);
	}
}

static void tall_searches_frame(struct screen_tall *tall)
{
	long index;

	if (tall_search_editing(tall))
	{
		struct screen_search *search = &tall->searches[tall->search_editing];

		if (!ui_widget_port_hover_focused() &&
			(tall->body->focused_child != search->list || search->list->focused_child != search->field))
		{
			tall_search_end(tall);
		}
	}
	for (index = 0; index < tall->search_count; index++)
	{
		struct screen_search *search = &tall->searches[index];
		char words[MENU_SCREEN_MAXIMUM_TEXT];
		boolean editing = tall->search_editing == index;
		boolean shown;

		boolean usable = tall_shown(tall, search->block);

		tall_binding(tall, search->block->value, words, sizeof(words));
		shown = usable && (editing || words[0]);
		visible_set_safe(search->title, !shown);
		visible_set_safe(search->icon, usable && !shown);
		if (search->list && search->list != tall->titles)
			search->list->visible = usable;
		/* (a touchscreen's bar, lit while the focus is on it) */
		if (search->icon && search->icon->animation.number_of_sprite_frames > 2)
			search->icon->animation.current_frame_index = (short)(tall->body->focused_child == search->list &&
				search->list->focused_child == search->icon);
		visible_set_safe(search->field, shown);
		visible_set_safe(search->clear, shown);
		if (!search->field || !shown)
			continue;
		pc_menu_text_field_show(search->field, words, editing);
		/* (the words typed so far: its value's, filtering as each is typed) */
		if (editing && tall_search_editing(tall))
			screen_value_set(search->block->value, pc_menu_text_field_words());
		/* (words longer than the field: their end shown) */
		{
			wchar_t *text = search->field->parameters.text_box.text;
			short width = (short)(search->field_width_base + tall_wide(search->field_grow, TRUE, FALSE) - 8);

			while (text && text[0] && text[1] && pc_menu_text_width(search->field, (unsigned short const *)text) > width)
				{
				long length = 0;

				while (text[length])
					length++;
				memmove(text, text + 1, length * sizeof(wchar_t));
			}
			search->field->animation.current_frame_index = (short)editing;
		}
	}
	tall_focus_off_hidden(tall->titles);
	for (index = 0; index < tall->search_count; index++)
		tall_focus_off_hidden(tall->searches[index].list);
}

/* the rows: the source's, from its first, each its cells or a heading;
each row's picture normal, focused or chosen */
/* port: how much further than its box a plate's label may run this frame:
where its row's value is a page's arrow alone (MENU_TABLE_OPENS_PAGE, no
words or pill), on to that arrow, TALL_BADGE_GAP short of it, as a label
runs to the words or pill after it; else none. The arrow stands at its
control's left (tall_plate_arrows), so the label's column past its box is
empty: one rule for every row that opens a page (b19's BUTTON FOR AN
ACTION cut short to "ACTI" by its column) */
static short tall_label_reach(struct screen_tall *tall, struct screen_row_widgets const *row, short row_index,
	boolean focused, short label_column)
{
	struct screen_box const *label = tall_box_of(tall, row->text[label_column]);
	short column_index;

	if (!tall->plates || !tall->source || !label)
		return 0;
	for (column_index = 0; column_index < tall->column_count; column_index++)
	{
		struct screen_box const *control;
		struct menu_table_cell cell;
		short reach;

		if (tall->columns[column_index].block->cell != MENU_SCREEN_CELL_CONTROL || !row->text[column_index])
			continue;
		memset(&cell, 0, sizeof(cell));
		cell.frame = NONE;
		cell.speaker = NONE;
		cell.control_value = NONE;
		cell.control_mark = NONE;
		tall->source->cell(row_index, tall->columns[column_index].block->id, focused, &cell);
		control = tall_box_of(tall, row->text[column_index]);
		if (cell.opens != MENU_TABLE_OPENS_PAGE || cell.badge[0] || !control || control->at_x <= label->at_x)
			return 0;
		reach = (short)(control->at_x - (label->at_x + tall_width(tall, row->text[label_column])) - TALL_BADGE_GAP);
		return (short)MAX(reach, 0);
	}
	return 0;
}

/* a control cell's place (kind="control") past the room its pill takes, as
it is on the screen now (tall_place's): its left and its width */
static void tall_control_span(struct screen_row_widgets const *row, short column_index, short *left, short *width)
{
	short room = row->control_room[column_index];
	short grow = row->control_grow[column_index];

	*left = (short)(row->control_x[column_index] + room + tall_wide(row->control_move[column_index], grow != 0,
		FALSE));
	*width = (short)(row->control_width[column_index] - room + tall_wide(grow, TRUE, FALSE));
}

/* a control cell's words placed over a part of its place past its pill's
room: from x to x + width (0 up, out of its width at 4:3), growing with it
(wide: none, it keeps its width, moved as far as the place's right is
when it is at the right) */
static void tall_control_place(struct screen_tall *tall, struct screen_row_widgets const *row, short column_index,
	struct widget_instance *widget, short from, short width, boolean fixed)
{
	struct screen_box *box = tall_box_of(tall, widget);
	short room = row->control_room[column_index];
	short whole = (short)(row->control_width[column_index] - room);
	short grow = row->control_grow[column_index];

	if (!box || whole <= 0)
		return;
	box->x = (short)(row->control_x[column_index] + room + from);
	box->width = width;
	box->dx = (short)(row->control_move[column_index] + (fixed ? (from > 0 ? grow : 0) : (long)grow * from / whole));
	box->dw = (short)(fixed ? 0 : (long)grow * width / whole);
	widget->visible = TRUE;
}

/* a colour (0xRRGGBBAA) of words a third as strong for a control not
enabled (C16): a third of the way from the colour under its plate to it
(words are drawn with no alpha of their own) */
static unsigned long tall_control_dimmed(unsigned long color, boolean disabled)
{
	unsigned long faded = color & 0xFFUL, shift;

	if (!disabled)
		return color;
	for (shift = 8; shift <= 24; shift += 8)
		faded |= (((color >> shift) & 0xFFUL) + 2 * ((TALL_PLATE_SEEN >> (shift - 8)) & 0xFFUL)) / 3 << shift;
	return faded;
}

/* a control cell's frame (kind="control"): its words, its pill, and the
control its source gives it: segments whose words each fit theirs (on a
touchscreen each a tap wide at least), a bar between its arrows, a pip
before its words; else its words alone */
/* a pill's width: its words' and a pad each side, at least a short word's
(every pill is one capsule, tall_control_draw's, as wide as its words) */
static short tall_badge_pill(struct widget_instance *badge, unsigned short const *words)
{
	return (short)MAX(TALL_BADGE_WIDTH, pc_menu_text_width(badge, words) + 2 * TALL_CONTROL_PILL_PAD);
}

static void tall_control_frame(struct screen_tall *tall, struct screen_row_widgets *row, short column_index,
	struct menu_table_cell *cell, boolean focused, boolean right)
{
	struct widget_instance *text = row->text[column_index];
	struct widget_instance *const *choices = row->choice[column_index];
	struct screen_box *box = tall_box_of(tall, text);
	short control = cell->control, count = cell->control_count;
	short width = tall_width(tall, text), room = 0, pip = 0, pill = 0, drawn, choice, whole, x;
	unsigned short none[1] = { 0 };
	boolean spin;

	if (row->badge[column_index] && cell->badge[0])
	{
		pill = tall_badge_pill(row->badge[column_index], cell->badge);
		room = (short)(pill + TALL_BADGE_GAP);
	}
	row->control_room[column_index] = (short)(tall->plates || control == MENU_TABLE_CONTROL_SEGMENTS ||
		control == MENU_TABLE_CONTROL_BAR ? room : 0);
	whole = (short)(width - row->control_room[column_index]);
	if (control == MENU_TABLE_CONTROL_SEGMENTS)
	{
		short each = (short)(count > 0 ? whole / count : 0);

		if (count < 2 || count > MENU_TABLE_CHOICES ||
			(ui_widget_port_touch_menus() && each < TALL_CONTROL_TAP))
		{
			control = MENU_TABLE_CONTROL_NONE;
		}
		for (choice = 0; control != MENU_TABLE_CONTROL_NONE && choice < count; choice++)
		{
			if (!choices[choice] ||
				pc_menu_text_width(choices[choice], cell->choices[choice]) > each - 2 * TALL_CONTROL_INSET)
			{
				control = MENU_TABLE_CONTROL_NONE;
			}
		}
	}
	if (control == MENU_TABLE_CONTROL_BAR && (!choices[2] || whole < 4 * TALL_CONTROL_ARROW))
		control = MENU_TABLE_CONTROL_NONE;
	/* (a plate's: a pip's words alone; its words, alone or on its bar,
	centred between arrows past its pill) */
	if (tall->plates && control == MENU_TABLE_CONTROL_PIP)
		control = MENU_TABLE_CONTROL_NONE;
	/* (none on a value of no words, control or page: a HELP page's row's,
	user 2026-11-24 item 15) */
	spin = tall->plates && control != MENU_TABLE_CONTROL_SEGMENTS && choices[0] &&
		whole > 2 * TALL_PLATE_ARROW_ROOM && (cell->text[0] || control != MENU_TABLE_CONTROL_NONE || cell->opens);
	if ((control == MENU_TABLE_CONTROL_NONE || control == MENU_TABLE_CONTROL_PIP) && !spin)
		row->control_room[column_index] = 0;
	row->control_spin[column_index] = spin;
	row->control_opens[column_index] = cell->opens;
	row->control[column_index] = control;
	row->control_count[column_index] = count;
	row->control_value[column_index] = cell->control_value;
	row->control_mark[column_index] = cell->control_mark;
	row->control_limit[column_index] = cell->control_limit;
	row->control_disabled[column_index] = cell->disabled;
	row->control_focused[column_index] = focused;
	for (choice = 0; choice < MENU_TABLE_CHOICES; choice++)
		visible_set_safe(choices[choice], FALSE);
	/* (its words: alone, or after a pip; none in the place of segments or a
	bar, whose own words are their choices') */
	text->visible = TRUE;
	if (control == MENU_TABLE_CONTROL_PIP)
		pip = (short)(TALL_CONTROL_PIP_WIDTH + TALL_CONTROL_PIP_GAP);
	if ((control == MENU_TABLE_CONTROL_NONE || control == MENU_TABLE_CONTROL_PIP) && !spin)
	{
		if (cell->fallback[0] && pc_menu_text_width(text, cell->text) > width - room - pip)
			csmemcpy(cell->text, cell->fallback, sizeof(cell->text));
		drawn = pc_menu_text_fit(text, cell->text, (short)(width - room - pip));
	}
	else
		drawn = pc_menu_text_fit(text, none, width);
	row->control_words[column_index] = drawn;
	tall_color(tall, text, cell->color);
	/* (its pill: before right words and a pip, after left ones; at the
	left of segments or a bar) */
	if (row->badge[column_index])
	{
		char badge[MENU_TABLE_BADGE_LENGTH * 3];
		long letter;

		for (letter = 0; letter < MENU_TABLE_BADGE_LENGTH - 1 && cell->badge[letter]; letter++)
			badge[letter] = (char)cell->badge[letter];
		badge[letter] = 0;
		row->badge[column_index]->visible = pill > 0;
		row->control_pill[column_index] = pill;
		tall_text_set(row->badge[column_index], badge);
		x = (short)(box->x + drawn + pip + TALL_BADGE_GAP);
		if (row->control_room[column_index])
			x = box->x;
		else if (right)
			x = (short)(box->x + width - drawn - pip - TALL_BADGE_GAP - pill);
		tall_box_of(tall, row->badge[column_index])->x = x;
		if (pill)
			tall_box_of(tall, row->badge[column_index])->width = pill;
	}
	/* (segments' words, each centred in its own; a bar's value centred on
	it and its arrows at its ends, an end's a third as bright at its
	limit) */
	if (control == MENU_TABLE_CONTROL_SEGMENTS)
	{
		short base = (short)(row->control_width[column_index] - row->control_room[column_index]);

		for (choice = 0; choice < count; choice++)
		{
			short from = (short)((long)base * choice / count);
			short to = (short)((long)base * (choice + 1) / count);

			tall_control_place(tall, row, column_index, choices[choice], from, (short)(to - from), FALSE);
			pc_menu_text_fit(choices[choice], cell->choices[choice], (short)((to - from) - 2 * TALL_CONTROL_INSET));
			tall_color(tall, choices[choice], tall_control_dimmed(choice == cell->control_value ?
				TALL_CONTROL_WORDS : TALL_CONTROL_WORDS_BLUE, cell->disabled != 0));
		}
	}
	else if (spin)
	{
		short base = (short)(row->control_width[column_index] - row->control_room[column_index]);

		/* (a page's words none: its arrow alone says it opens one) */
		if (cell->opens != MENU_TABLE_OPENS_PAGE)
		{
			if (cell->fallback[0] && pc_menu_text_width(choices[0], cell->text) > whole - 2 * TALL_PLATE_ARROW_ROOM)
				csmemcpy(cell->text, cell->fallback, sizeof(cell->text));
			tall_control_place(tall, row, column_index, choices[0], TALL_PLATE_ARROW_ROOM,
				(short)(base - 2 * TALL_PLATE_ARROW_ROOM), FALSE);
			pc_menu_text_fit(choices[0], cell->text, (short)(whole - 2 * TALL_PLATE_ARROW_ROOM));
			tall_color(tall, choices[0], tall_control_dimmed(TALL_CONTROL_WORDS, cell->disabled != 0));
		}
	}
	else if (control == MENU_TABLE_CONTROL_BAR)
	{
		short base = (short)(row->control_width[column_index] - row->control_room[column_index]);
		unsigned short arrow[2] = { 0, 0 };

		tall_control_place(tall, row, column_index, choices[0], TALL_CONTROL_ARROW,
			(short)(base - 2 * TALL_CONTROL_ARROW), FALSE);
		pc_menu_text_fit(choices[0], cell->text, (short)(whole - 2 * TALL_CONTROL_ARROW - 2 * TALL_CONTROL_INSET));
		tall_color(tall, choices[0], tall_control_dimmed(TALL_CONTROL_WORDS, cell->disabled != 0));
		for (choice = 1; choice <= 2; choice++)
		{
			arrow[0] = (unsigned short)(choice == 1 ? 0x2039 : 0x203A);
			tall_control_place(tall, row, column_index, choices[choice], (short)(choice == 1 ? 0 :
				base - TALL_CONTROL_ARROW), TALL_CONTROL_ARROW, TRUE);
			pc_menu_text_fit(choices[choice], arrow, TALL_CONTROL_ARROW);
			tall_color(tall, choices[choice], tall_control_dimmed(cell->control_limit == (choice == 1 ? -1 : 1) ?
				(TALL_CONTROL_WORDS_BLUE & ~0xFFUL) | 0x55UL : TALL_CONTROL_WORDS_BLUE, cell->disabled != 0));
		}
	}
}

/* where along a row's control cell's segments or bar a click or a tap at x
(the screen's) is, in thousandths: NONE, not on one */
static short tall_control_at(struct screen_row_widgets const *row, short x)
{
	short column_index;

	for (column_index = 0; column_index < TALL_MAXIMUM_COLUMNS; column_index++)
	{
		short control = row->control[column_index];
		short left, width, arrow = (short)(row->control_spin[column_index] ? TALL_PLATE_ARROW_ROOM : TALL_CONTROL_ARROW);

		if (!row->text[column_index] || (control != MENU_TABLE_CONTROL_SEGMENTS && control != MENU_TABLE_CONTROL_BAR))
			continue;
		tall_control_span(row, column_index, &left, &width);
		if (control == MENU_TABLE_CONTROL_BAR)
		{
			left = (short)(left + arrow);
			width = (short)(width - 2 * arrow);
		}
		if (width <= 0 || x < left || x >= left + width)
			return NONE;
		return (short)PIN((long)(x - left) * 1000 / width, 0, 999);
	}
	return NONE;
}

/* port: which of a row's value's arrows x (the screen's) is on: -1 its left,
1 its right, 0 neither (feedback 2026-11-24-b): a plate's value's halves,
its left half its left arrow's, its right half its right's (user 2026-11-26
item 6: a click steps the way the pointer is, that arrow lit,
tall_plate_arrows); a bar's arrows as wide as the room the drawing keeps
for them at its ends (TALL_CONTROL_ARROW), its middle its pick; none on a
value opening a list, a page or the changes, on segments or on one with no
arrows (tall_control_at, the draw) */
static short tall_control_arrow(struct screen_row_widgets const *row, short x)
{
	short column_index;

	for (column_index = 0; column_index < TALL_MAXIMUM_COLUMNS; column_index++)
	{
		short control = row->control[column_index];
		short left, width, arrow;

		if (!row->text[column_index] || (!row->control_spin[column_index] && control != MENU_TABLE_CONTROL_BAR))
			continue;
		if (row->control_opens[column_index] != MENU_TABLE_OPENS_NONE)
			return 0;
		arrow = (short)(row->control_spin[column_index] ? TALL_PLATE_ARROW_ROOM : TALL_CONTROL_ARROW);
		tall_control_span(row, column_index, &left, &width);
		if (width < 2 * arrow)
			return 0;
		if (control != MENU_TABLE_CONTROL_BAR)
			return (short)(x < left || x >= left + width ? 0 : x < left + width / 2 ? -1 : 1);
		if (x >= left && x < left + arrow)
			return -1;
		if (x >= left + width - arrow && x < left + width)
			return 1;
		return 0;
	}
	return 0;
}

static boolean tall_rows_over(struct screen_tall *tall, short x, short y);
static boolean tall_heading_back_at(struct screen_tall *tall, struct screen_row_widgets const *row, real x, real y);

/* port: a row's value's place as its action runs, where a list pop-up it
opens goes (menu_table_popup_anchor, M5): its last cell of words, with its
plate's room at its ends */
static void tall_anchor(struct screen_tall *tall, short slot)
{
	struct screen_row_widgets const *row;
	struct screen_box *box, *row_box;
	short column_index;

	if (slot < 0 || slot >= tall->row_count)
		return;
	row = &tall->rows[slot];
	row_box = tall_box_of(tall, row->row);
	for (column_index = (short)(tall->column_count - 1); row_box && column_index >= 0; column_index--)
	{
		if (!row->text[column_index] || (box = tall_box_of(tall, row->text[column_index])) == NULL)
			continue;
		menu_table_popup_anchor.x = (short)(box->at_x - TALL_PLATE_CELLS_X);
		menu_table_popup_anchor.width = (short)(tall_width(tall, row->text[column_index]) + 2 * TALL_PLATE_CELLS_X);
		menu_table_popup_anchor.y = (short)(row_box->at_y - tall->shift);
		menu_table_popup_anchor.height = tall->row_height;
		return;
	}
}

/* port: where along a row's slider bar x is, in thousandths (clamped to its
ends, or NONE off it); NONE, the row has none */
static short tall_control_bar(struct screen_row_widgets const *row, short x, boolean clamp)
{
	short column_index;

	for (column_index = 0; column_index < TALL_MAXIMUM_COLUMNS; column_index++)
	{
		short left, width, arrow = (short)(row->control_spin[column_index] ? TALL_PLATE_ARROW_ROOM : TALL_CONTROL_ARROW);

		if (!row->text[column_index] || row->control[column_index] != MENU_TABLE_CONTROL_BAR)
			continue;
		tall_control_span(row, column_index, &left, &width);
		left = (short)(left + arrow);
		width = (short)(width - 2 * arrow);
		if (width <= 0 || (!clamp && (x < left || x >= left + width)))
			return NONE;
		return (short)PIN((long)(x - left) * 1000 / width, 0, 999);
	}
	return NONE;
}

/* port: a slider's bar of a table scrolling by the pixel pressed and held
(M5): its value follows the pointer along the bar, past its ends too, until
the button is let go (menu_table_source's drag); a press anywhere else drags
nothing */
static void tall_slider_drag(struct screen_tall *tall, struct menu_table_view const *view)
{
	short x, y, slot, pick;

	/* (a list pop-up open over it: its press is the pop-up's, held on
	past the pop-up's close too, dragging nothing) */
	if (tall_under_listing(tall))
	{
		tall->drag_index = NONE;
		tall->drag_held = TRUE;
		return;
	}
	if (!ui_widget_port_pointer(&x) || !screen_pointer_at(&x, &y))
	{
		tall->drag_index = NONE;
		tall->drag_held = FALSE;
		return;
	}
	if (!tall->drag_held)
	{
		tall->drag_held = TRUE;
		tall->drag_index = NONE;
		tall->drag_x0 = x;
		tall->drag_moved = FALSE;
		for (slot = 0; tall_rows_over(tall, x, y) && slot < tall->row_count; slot++)
		{
			struct screen_row_widgets const *row = &tall->rows[slot];
			struct screen_box *box = tall_box_of(tall, row->row);

			if (!row->row || !row->row->visible || !box || y < box->at_y - tall->shift ||
				y >= box->at_y - tall->shift + tall->row_height)
				continue;
			if (tall_control_bar(row, x, FALSE) != NONE)
				tall->drag_index = (short)(view->first + slot);
			break;
		}
	}
	slot = (short)(tall->drag_index - view->first);
	if (tall->drag_index == NONE || slot < 0 || slot >= tall->row_count)
		return;
	if (!tall->drag_moved && (real)ABS(x - tall->drag_x0) < MENU_SLIDER_DOUBLE_SLOP)
		return;
	tall->drag_moved = TRUE;
	pick = tall_control_bar(&tall->rows[slot], x, TRUE);
	if (pick != NONE)
		tall->source->drag(tall->drag_index, pick);
}

/* port: a table scrolling by the pixel's thumb, in the screen's units: its
x, its top along its track (the rows' window, from rows_y), its height and
the track's; FALSE while its rows fit (tall_scroll_draw draws it there) */
static boolean tall_thumb_place(struct screen_tall *tall, real *x, real *top, real *height, real *track)
{
	struct screen_box *row_box;
	real most;

	if (!tall->scrolls || tall->view.step <= 0.0f || tall->view.content <= tall->view.window || !tall->row_count ||
		!(row_box = tall_box_of(tall, tall->rows[0].row)))
		return FALSE;
	*track = tall->view.window;
	most = tall->view.content - tall->view.window;
	*height = MAX(TALL_THUMB_LEAST, *track * tall->view.window / tall->view.content);
	*top = (*track - *height) * PIN(tall->view.offset / most, 0.0f, 1.0f);
	*x = (real)(row_box->at_x + tall_width(tall, tall->rows[0].row)) + TALL_THUMB_GAP;
	return TRUE;
}

/* port: the view's offset for the thumb's top at grab_top + moved along a
track of the thumb's height: its rows' most at the track's foot */
static real tall_thumb_offset(real grab_top, real moved, real track, real height, real most)
{
	real range = track - height;

	if (range <= 0.0f || most <= 0.0f)
		return 0.0f;
	return PIN(grab_top + moved, 0.0f, range) / range * most;
}

/* port: the autoscroll's speed, units a second (+ down), for the pointer
from units away from its anchor (+ below): none within TALL_AUTO_DEAD */
static real tall_auto_speed(short from)
{
	real past = (real)(from > TALL_AUTO_DEAD ? from - TALL_AUTO_DEAD : from < -TALL_AUTO_DEAD ? from + TALL_AUTO_DEAD : 0);

	return PIN(past * TALL_AUTO_RATE, -TALL_AUTO_MOST, TALL_AUTO_MOST);
}

/* port: a table scrolling by the pixel's scrollbar (feedback 2026-11-24-b):
the left button pressed on the thumb, or its track (the thumb's top then
under the pointer, its middle), holds it, the view following the pointer
until let go; the middle button pressed over the rows or the thumb starts
the autoscroll (as a browser's), the view running toward the pointer's side
of the anchor the press left, faster further from it, until the middle
button or the left is pressed again, the rows fit or a list pop-up opens
over it. Called before tall_slider_drag, whose drag_held is last frame's */
static void tall_scrollbar(struct screen_tall *tall, struct menu_table_view const *view)
{
	real x, top, height, track;
	short pointer_x = 0, pointer_y = 0;
	boolean placed = tall_thumb_place(tall, &x, &top, &height, &track);
	boolean read = screen_pointer_at(&pointer_x, &pointer_y);
	short held_x;
	boolean held = ui_widget_port_pointer(&held_x) && read;
	boolean on_thumb = placed && read && (real)pointer_x >= x - TALL_THUMB_GAP &&
		(real)pointer_x < x + TALL_THUMB_WIDTH + TALL_THUMB_GRIP &&
		pointer_y >= tall->rows_y && (real)pointer_y < (real)tall->rows_y + track;
	short click_x, click_y;

	if (!placed || tall_under_listing(tall))
	{
		tall->thumb_held = FALSE;
		tall->thumb_wide = 0.0f;
		tall->auto_on = FALSE;
		(void)ui_widget_port_take_middle();
		return;
	}
	/* (the thumb wider while the pointer is on it, not dragging the rows, or
	while it is held) */
	{
		real wide = (on_thumb && !tall->drag_held) || tall->thumb_held ? 1.0f : 0.0f;
		real step = view->elapsed > 0 ? (real)view->elapsed / TALL_THUMB_GROW_MS : 1.0f;

		tall->thumb_wide = wide > tall->thumb_wide ? MIN(wide, tall->thumb_wide + step) :
			MAX(wide, tall->thumb_wide - step);
	}
	/* (the autoscroll: a middle press starts it or stops it; a left press
	stops it, its click taken) */
	if (ui_widget_port_take_middle())
	{
		if (tall->auto_on)
			tall->auto_on = FALSE;
		else if (read && (on_thumb || tall_rows_over(tall, pointer_x, pointer_y)))
		{
			tall->auto_on = TRUE;
			tall->auto_x = pointer_x;
			tall->auto_y = pointer_y;
		}
	}
	if (tall->auto_on && (screen_take_click(&click_x, &click_y) | (held && !tall->drag_held)))
	{
		tall->auto_on = FALSE;
		tall->drag_held = TRUE;
		tall->drag_index = NONE;
		return;
	}
	if (tall->auto_on && view->elapsed > 0)
	{
		real speed = tall_auto_speed((short)(pointer_y - tall->auto_y));

		if (speed != 0.0f)
			tall->source->scroll_to(view->offset + speed * (real)view->elapsed / 1000.0f);
	}
	/* (the thumb: taken by a press on it or its track, then dragged) */
	if (!held)
	{
		tall->thumb_held = FALSE;
		return;
	}
	if (!tall->drag_held && on_thumb)
	{
		tall->thumb_held = TRUE;
		tall->thumb_y0 = pointer_y;
		tall->thumb_top0 = (real)(pointer_y - tall->rows_y) >= top && (real)(pointer_y - tall->rows_y) < top + height ?
			top : (real)(pointer_y - tall->rows_y) - height / 2.0f;
	}
	if (tall->thumb_held)
		tall->source->scroll_to(tall_thumb_offset(tall->thumb_top0, (real)(pointer_y - tall->thumb_y0), track, height,
			view->content - view->window));
}

static void tall_rows_frame(struct screen_tall *tall, struct widget_instance *screen)
{
	struct menu_table_view *view = &tall->view;
	boolean touch = ui_widget_port_touch_menus() != 0;
	long index, column_index;
	short focused = NONE;
	short headed = NONE;

	for (index = 0; index < tall->row_count; index++)
	{
		if (tall->rows[index].row && tall->body->focused_child == tall->rows[index].row)
			focused = (short)index;
	}
	memset(view, 0, sizeof(*view));
	view->screen = screen;
	view->shown = tall->row_count;
	view->focused = focused;
	view->hover = ui_widget_port_hover_focused();
	view->titles = tall->titles && tall->titles->visible;
	view->lanes = tall->lanes;
	view->chosen = NONE;
	view->focus = NONE;
	view->pointer = -1.0f;
	view->cursor = -1.0f;
	/* port: (a table scrolling by the pixel: its pitch, its window, the
	time since the last frame, and the pointer's place in the window while
	the pointer is the device last used) */
	if (tall->scrolls)
	{
		unsigned long now = ui_widget_port_milliseconds();
		short pointer_x, pointer_y;
		boolean read;

		view->step = (float)tall->row_step;
		view->window = (float)(tall_rows_bottom(tall) - tall->rows_y);
		view->elapsed = tall->frame_at ? (long)MIN(now - tall->frame_at, 1000UL) : 0;
		tall->frame_at = now;
		/* (the cursor where it was last read, this frame or before) */
		read = screen_pointer_at(&pointer_x, &pointer_y);

		if (!tall_under_listing(tall) && tall_rows_over(tall, pointer_x, pointer_y))
		{
			/* (feedback 23: a row's band centred on its drawn box, half the
			gap between plates above it and half below; not the box's top
			and all the gap under it, where the row above kept the pointer) */
			view->cursor = (float)(pointer_y - tall->rows_y) + (float)(tall->row_step - tall->row_height) / 2.0f;
			/* (not while the pointer rests where the click that put this
			screen on top left it: tall_pointer_moved_since_top) */
			tall_pointer_top_seen(widget_instance_get_topmost_parent(screen));
			if (read && ui_widget_port_pointer_focused() && tall_pointer_moved_since_top)
				view->pointer = view->cursor;
		}
	}
	if (tall->source)
		tall->source->update(view);
	if (tall->scrolls && tall->source && tall->source->scroll_to)
		tall_scrollbar(tall, view);
	if (tall->scrolls && tall->source->drag && !tall->thumb_held)
		tall_slider_drag(tall, view);
	else if (tall->thumb_held)
		tall->drag_held = TRUE;
	if (view->focus != NONE && view->focus >= 0 && view->focus < tall->row_count && tall->rows[view->focus].row)
	{
		tall->rows[view->focus].row->visible = TRUE;
		tall_focus(tall->body, tall->rows[view->focus].row);
	}
	if (view->focus_titles && tall->titles && tall->titles->visible)
		tall_focus(tall->body, tall->titles);
	if (tall->lanes > 1)
		tall_lanes_frame(tall);
	/* port: (a table of plates' first heading among all its rows, not
	only those in sight: the rows from it on are under a heading, whatever
	the source's grouping) */
	if (tall->plates && tall->lanes < 2 && tall->source)
	{
		unsigned short heading_words[MENU_TABLE_TEXT_LENGTH];
		short row;

		for (row = 0; row < view->count && headed == NONE; row++)
		{
			if (tall->source->heading(row, heading_words, MENU_TABLE_TEXT_LENGTH))
				headed = row;
		}
	}
	for (index = 0; index < tall->row_count; index++)
	{
		struct screen_row_widgets *row = &tall->rows[index];
		short row_index = (short)(view->first + index);
		unsigned short words[MENU_TABLE_TEXT_LENGTH];
		boolean heading;
		boolean row_focused = tall->body->focused_child == row->row;
		int state = MENU_TABLE_ROW_PLAIN;

		if (!row->row)
			continue;
		/* (a table of lanes': every place its own row, shown while the
		source has a row there; a row marked framed, the brighter with the
		focus) */
		if (tall->lanes > 1)
			row_index = (short)index;
		if (tall->source && tall->source->state && row_index < view->count)
			state = tall->source->state(row_index);
		row->row->visible = row_index < view->count && state != MENU_TABLE_ROW_NONE;
		row->row->disabled = !row->row->visible;
		if (!row->row->visible)
			continue;
		heading = tall->lanes < 2 && tall->source && tall->source->heading(row_index, words, MENU_TABLE_TEXT_LENGTH);
		visible_set_safe(row->heading, heading);
		row->plate_heading = heading;
		row->plate_back = heading && tall->source->heading_click && tall->source->heading_click(row_index, 0);
		row->plate_under = !heading && headed != NONE && row_index > headed;
		row->plate_edited = FALSE;
		row->plate_disabled = FALSE;
		row->plate_pin = 0;
		/* (the game chosen marked while the focus is on the rows, the
		pointer's or the keyboard's; with a controller's prompts not while
		it is on another block, which alone looks focused then) */
		row->row->animation.current_frame_index = (short)(heading ? 0 : row_index == view->chosen &&
			(focused != NONE || view->hover || halo_keyboard_prompts() || ui_widget_port_pointer_focused()) ? 2 :
			row_focused && !tall->scrolls ? 1 : 0);
		if (tall->lanes > 1)
			row->row->animation.current_frame_index = (short)((state == MENU_TABLE_ROW_MARKED ? 2 : 0) + row_focused);
		if (heading)
		{
			pc_menu_text_fit(row->heading, words, tall_width(tall, row->heading));
			/* (dimmer than the rows under it, a section's label, not a row) */
			tall_color(tall, row->heading, tall->plates ? TALL_CONTROL_WORDS_BLUE : TALL_HEADING_COLOR);
			/* port: (the way back's words white while the pointer is over
			them, as the band's detail's: a click there goes back) */
			if (tall_pointer_known && tall_pointer_moved_since_top && ui_widget_port_pointer_focused() &&
				!tall_under_listing(tall) &&
				tall_heading_back_at(tall, row, (real)tall_pointer_x, (real)tall_pointer_y))
				tall_color(tall, row->heading, 0xFFFFFFFFUL);
		}
		for (column_index = 0; column_index < tall->column_count; column_index++)
		{
			struct screen_column const *column = &tall->columns[column_index];
			struct menu_table_cell cell;
			short width, drawn, room = 0, pill, x, choice;
			struct screen_box *box;

			row->symbol_fill[column_index] = 0;
			row->swatch[column_index] = 0;
			if (heading)
			{
				visible_set_safe(row->text[column_index], FALSE);
				visible_set_safe(row->badge[column_index], FALSE);
				visible_set_safe(row->lock[column_index], FALSE);
				visible_set_safe(row->picture[column_index], FALSE);
				row->control[column_index] = MENU_TABLE_CONTROL_NONE;
				for (choice = 0; choice < MENU_TABLE_CHOICES; choice++)
					visible_set_safe(row->choice[column_index][choice], FALSE);
				continue;
			}
			memset(&cell, 0, sizeof(cell));
			cell.frame = NONE;
			cell.speaker = NONE;
			cell.control_value = NONE;
			cell.control_mark = NONE;
			if (tall->source)
				tall->source->cell(row_index, column->block->id, row_focused, &cell);
			row->plate_edited |= cell.edited != 0;
			row->plate_disabled |= cell.disabled != 0;
			if (tall->table && tall->table->pin_action)
				row->plate_pin = (short)MAX(row->plate_pin, cell.pin);
			if (row->picture[column_index])
			{
				row->picture[column_index]->visible = cell.frame != NONE;
				row->picture[column_index]->animation.current_frame_index = (short)MAX(cell.frame, 0);
			}
			if (!row->text[column_index])
				continue;
			if (column->block->cell == MENU_SCREEN_CELL_CONTROL)
			{
				tall_control_frame(tall, row, column_index, &cell, row_focused, column->block->right != 0);
				/* (its words a field being typed into: its row's) */
				if (cell.editing && pc_menu_text_field_editing(NULL))
				{
					row->control[column_index] = MENU_TABLE_CONTROL_NONE;
					for (choice = 0; choice < MENU_TABLE_CHOICES; choice++)
						visible_set_safe(row->choice[column_index][choice], FALSE);
					visible_set_safe(row->badge[column_index], FALSE);
					pc_menu_text_field_show(row->text[column_index], "", TRUE);
				}
				continue;
			}
			row->text[column_index]->visible = TRUE;
			width = tall_width(tall, row->text[column_index]);
			/* (a plate's label: on to its page's arrow, where its row's
			value is that arrow alone) */
			if (column->block->cell == MENU_SCREEN_CELL_STRONG)
			{
				box = tall_box_of(tall, row->text[column_index]);
				box->reach = tall_label_reach(tall, row, row_index, row_focused, column_index);
				width = (short)(width + box->reach);
			}
			row->swatch[column_index] = cell.swatch;
			/* (room after the words for its pill, as wide as its words,
			and its lock) */
			pill = 0;
			if (row->badge[column_index] && cell.badge[0])
			{
				pill = tall_badge_pill(row->badge[column_index], cell.badge);
				room = (short)(pill + TALL_BADGE_GAP);
			}
			if (cell.lock)
				room = (short)(room + TALL_LOCK_WIDTH + TALL_BADGE_GAP);
			/* (its shorter words where its own would be cut short) */
			if (cell.fallback[0] && pc_menu_text_width(row->text[column_index], cell.text) > width - room)
				csmemcpy(cell.text, cell.fallback, sizeof(cell.text));
			/* (a plate's label as it is, no colon after it: user 2026-11-24
			item 19) */
			if (row->plate_under && column->block->cell == MENU_SCREEN_CELL_STRONG)
				room = (short)(room + TALL_PLATE_INDENT);
			drawn = pc_menu_text_fit(row->text[column_index], cell.text, (short)(width - room));
			if (column->block->cell == MENU_SCREEN_CELL_SYMBOL)
			{
				row->symbol_fill[column_index] = cell.fill;
				row->symbol_shape[column_index] = cell.frame;
				row->symbol_width[column_index] = drawn;
			}
			if (cell.speaker != NONE)
				pc_menu_speaker_note(row->text[column_index], cell.speaker);
			/* (a plate's: its label blue, white while its row is focused or
			chosen, its other words white; a third as strong not enabled) */
			if (tall->plates)
				tall_color(tall, row->text[column_index], tall_control_dimmed(column->block->cell ==
					MENU_SCREEN_CELL_STRONG && row->row->animation.current_frame_index == 0 ? TALL_CONTROL_WORDS_BLUE :
					TALL_CONTROL_WORDS, cell.disabled != 0));
			else
				tall_color(tall, row->text[column_index], cell.color ? cell.color :
					column->block->cell == MENU_SCREEN_CELL_STRONG ? 0xFFFFFFFFUL : 0);
			box = tall_box_of(tall, row->text[column_index]);
			x = (short)(box->x + drawn + TALL_BADGE_GAP);
			if (row->badge[column_index])
			{
				char badge[MENU_TABLE_BADGE_LENGTH * 3];
				long letter;

				for (letter = 0; letter < MENU_TABLE_BADGE_LENGTH - 1 && cell.badge[letter]; letter++)
					badge[letter] = (char)cell.badge[letter];
				badge[letter] = 0;
				row->badge[column_index]->visible = room && cell.badge[0];
				tall_text_set(row->badge[column_index], badge);
				tall_box_of(tall, row->badge[column_index])->x = x;
				row->control_pill[column_index] = pill;
				if (pill)
				{
					tall_box_of(tall, row->badge[column_index])->width = pill;
					x = (short)(x + pill + TALL_BADGE_GAP);
				}
			}
			if (row->lock[column_index])
			{
				row->lock[column_index]->visible = cell.lock != 0;
				tall_box_of(tall, row->lock[column_index])->x = (short)(x - 2);
				row->lock[column_index]->animation.current_frame_index = 1;
			}
			/* (a ping's bars before its number, if both fit) */
			if (column->block->cell == MENU_SCREEN_CELL_PING && row->picture[column_index])
				row->picture[column_index]->visible = cell.frame != NONE &&
					drawn + TALL_BARS_GAP + TALL_BARS_WIDTH <= width;
		}
		(void)touch;
	}
	/* (the words for no rows) */
	if (tall->empty)
	{
		char text[MENU_SCREEN_MAXIMUM_TEXT * 2];
		unsigned short wide_text[MENU_SCREEN_MAXIMUM_TEXT * 2];

		tall->empty->visible = view->count == 0;
		if (!view->count)
		{
			tall_text(tall, tall->table->empty, text, sizeof(text));
			tall_utf16(text, wide_text, NUMBEROF(wide_text));
			pc_menu_text_wrap(tall->empty, wide_text, tall_width(tall, tall->empty), 3);
		}
	}
	/* (its button: shown as its if says, the focus on it as it comes, as
	there is no row, but for the titles' while a search is typed into) */
	if (tall->table_bar)
	{
		boolean shown = tall_shown(tall, tall->table_button.block);
		struct widget_instance *bar = tall->table_bar;

		if (shown && !bar->visible && tall->body->focused_child != tall->titles &&
			!(tall->search_count && tall->body->focused_child == tall->searches[0].list))
			tall_focus(tall->body, bar);
		bar->visible = shown;
		bar->disabled = !shown;
		if (!shown && tall->body->focused_child == bar)
			tall->body->focused_child = NULL;
		/* (its words again, a binding's that may change: the co-op list's
		fix, which follows why it is empty) */
		if (shown && tall->table_button.widget && tall->table_button.block->label &&
			strchr(tall->table_button.block->label, '{'))
		{
			char label[MENU_SCREEN_MAXIMUM_TEXT];
			char text[MENU_SCREEN_MAXIMUM_TEXT];
			boolean touch = ui_widget_port_touch_menus() != 0;

			tall_text(tall, tall->table_button.block->label, label, sizeof(label));
			snprintf(text, sizeof(text), touch ? "%s%s" : "%s %s", touch ? "" :
				tall_key_picture(tall->table_button.block->key), label);
			tall_text_set(tall->table_button.widget, text);
		}
		if (bar->child)
			bar->child->animation.current_frame_index = (short)(tall->body->focused_child == bar);
	}
	/* port: (a table scrolling by the pixel: the part of a row scrolled
	past, its slots drawn up by it in tall_rows_offsets) */
	tall->shift = tall->scrolls ? (short)(view->shift + 0.5f) : 0;
}

/* port: a table's rows moved from where tall_place put them, after its
last placing this frame (M5): its slots up by the part of a row scrolled
past, and a plate's label under a heading (its words, pill and lock) in by
TALL_PLATE_INDENT */
static void tall_rows_offsets(struct screen_tall *tall)
{
	long index, column_index;
	boolean under = FALSE, pinned = FALSE, marks = FALSE;
	short in;

	/* (a table with pin marks: every row's label not under a heading in
	past their room, a row without a mark of its own too (R583's expand
	row), so the labels stay in line) */
	for (index = 0; index < tall->row_count; index++)
	{
		if (tall->rows[index].row && tall->rows[index].row->visible && tall->rows[index].plate_pin)
			marks = TRUE;
	}
	for (index = 0; index < tall->row_count; index++)
	{
		struct screen_row_widgets *row = &tall->rows[index];

		if (!row->row)
			continue;
		row->row->vertical_offset = (short)(row->row->vertical_offset - tall->shift);
		/* (a swatch's room before its words, item 10) */
		for (column_index = 0; column_index < tall->column_count; column_index++)
		{
			if (row->swatch[column_index] && row->text[column_index])
				row->text[column_index]->horizontal_offset = (short)(row->text[column_index]->horizontal_offset +
					TALL_SWATCH_ROOM);
		}
		if (!tall->plates || row->plate_heading || !row->row->visible ||
			(!row->plate_under && !row->plate_pin && !marks))
		{
			continue;
		}
		in = row->plate_under ? TALL_PLATE_INDENT : TALL_PLATE_PIN_ROOM;
		if (row->plate_under)
			under = TRUE;
		else
			pinned = TRUE;
		for (column_index = 0; column_index < tall->column_count; column_index++)
		{
			if (tall->columns[column_index].block->cell != MENU_SCREEN_CELL_STRONG)
				continue;
			if (row->text[column_index])
				row->text[column_index]->horizontal_offset = (short)(row->text[column_index]->horizontal_offset + in);
			if (row->badge[column_index])
				row->badge[column_index]->horizontal_offset = (short)(row->badge[column_index]->horizontal_offset + in);
			if (row->lock[column_index])
				row->lock[column_index]->horizontal_offset = (short)(row->lock[column_index]->horizontal_offset + in);
		}
	}
	/* port: (a table of plates' title, placed this frame in line with the
	plates' words (TALL_PLATE_TITLE_SHIFT), in line with the labels under
	its headings instead while the page has any, else with those in past
	their pin marks; user 2026-11-24 items 17 and 21) */
	if (tall->plates && tall->title && (under || pinned))
		tall->title->horizontal_offset = (short)(tall->title->horizontal_offset + (under ? TALL_PLATE_INDENT :
			TALL_PLATE_PIN_ROOM));
}

/* port: a plate's pin mark's left, from the plate's (PIN_ROOM before its
label's words, as tall_rows_offsets puts them) */
static real tall_pin_left(struct screen_row_widgets const *row)
{
	return (real)(TALL_PLATE_CELLS_X + (row->plate_under ? TALL_PLATE_INDENT : TALL_PLATE_PIN_ROOM) -
		TALL_PLATE_PIN_ROOM);
}

/* port: whether a place (the screen's units) is over a heading row's
words where that heading is the way back (its plate_back): its band's
height, its words' width and the band's detail's frame's pad either side */
static boolean tall_heading_back_at(struct screen_tall *tall, struct screen_row_widgets const *row, real x, real y)
{
	struct screen_box const *band, *words;
	real left, top, width;

	if (!row->plate_back || !row->row || !row->row->visible || !row->heading || !row->heading->visible ||
		!row->heading->parameters.text_box.text)
		return FALSE;
	band = tall_box_of(tall, row->row);
	words = tall_box_of(tall, row->heading);
	if (!band || !words)
		return FALSE;
	if (tall->scrolls && !tall_rows_over(tall, (short)x, (short)y))
		return FALSE;
	width = (real)pc_menu_text_width(row->heading, (unsigned short const *)row->heading->parameters.text_box.text);
	left = (real)words->at_x;
	top = (real)(band->at_y - tall->shift);
	return x >= left - TALL_DETAIL_FRAME_PAD && x < left + width + TALL_DETAIL_FRAME_PAD && y >= top &&
		y < top + (real)tall->row_height;
}

/* port: whether a place (the screen's units) is over a table's rows
window, scrolling by the pixel */
static boolean tall_rows_over(struct screen_tall *tall, short x, short y)
{
	struct screen_box *box = tall->row_count ? tall_box_of(tall, tall->rows[0].row) : NULL;

	return box && x >= box->at_x && x < box->at_x + tall_width(tall, tall->rows[0].row) &&
		y >= tall->rows_y && y < tall_rows_bottom(tall);
}

/* port: a widget's cut, where its table scrolls by the pixel: a row's, to
the rows window (a little over, for the focused plate's ring) */
/* port: (M6 item 10: a tab of a strip of more than fit, gliding: cut
between the keys that step them, from the right of the first to the left of
the last; FALSE: none) */
static boolean tall_tabs_window(struct screen_tall *tall, short *from, short *to)
{
	struct screen_box *left, *right;

	if (!tall->scrolls || !tall->strip || tall->tab_count <= tall->tab_fit || !tall->tab_keys[0] || !tall->tab_keys[1] ||
		!(left = tall_box_of(tall, tall->tab_keys[0])) || !(right = tall_box_of(tall, tall->tab_keys[1])))
		return FALSE;
	*from = (short)(left->at_x + tall_width(tall, tall->tab_keys[0]));
	*to = right->at_x;
	return *to > *from;
}

static boolean tall_tabs_cut(struct screen_tall *tall, struct widget_instance const *widget, point2d offset,
	rectangle2d *cut, real *fade)
{
	struct screen_box *box, *parent;
	short index, from, to;

	for (index = 0; index < tall->tab_count && tall->tab_widgets[index] != widget; index++)
		;
	if (index >= tall->tab_count || !(box = tall_box_of(tall, widget)) || !tall_tabs_window(tall, &from, &to))
		return FALSE;
	parent = box->parent != NONE ? &tall->boxes[box->parent] : NULL;
	cut->x0 = (short)(offset.x + from - (parent ? parent->at_x : 0));
	cut->x1 = (short)(offset.x + to - (parent ? parent->at_x : 0));
	cut->y0 = -16000;
	cut->y1 = 16000;
	/* (faded in from the keys' side it glides part past, as a row is from
	its window's edge: TALL_ROWS_FADE, user 2026-11-24) */
	fade[2] = offset.x + widget->horizontal_offset < cut->x0 ? (real)TALL_ROWS_FADE : 0.0f;
	fade[3] = offset.x + widget->horizontal_offset + tall->tab_span[index] > cut->x1 ? (real)TALL_ROWS_FADE : 0.0f;
	return TRUE;
}

static boolean tall_rows_cut(struct screen_tall *tall, struct widget_instance const *widget, point2d offset,
	rectangle2d *cut, real *fade)
{
	struct screen_box *box, *parent;
	short index, top, row_top;

	if (!tall->scrolls || !widget)
		return FALSE;
	if (tall_tabs_cut(tall, widget, offset, cut, fade))
		return TRUE;
	for (index = 0; index < tall->row_count && tall->rows[index].row != widget; index++)
		;
	if (index >= tall->row_count || !(box = tall_box_of(tall, widget)))
		return FALSE;
	parent = box->parent != NONE ? &tall->boxes[box->parent] : NULL;
	top = (short)(offset.y + tall->rows_y - (parent ? parent->at_y : 0));
	cut->x0 = -16000;
	cut->x1 = 16000;
	cut->y0 = (short)(top - TALL_ROWS_CUT_OVER);
	cut->y1 = (short)(top + tall_rows_bottom(tall) - tall->rows_y + TALL_ROWS_CUT_OVER);
	/* (item 13: faded at an end it is scrolled part past, not at one it is
	in from, so a row whole in the window, its ring and all, is not) */
	row_top = (short)(offset.y + widget->vertical_offset);
	fade[0] = row_top < top ? (real)TALL_ROWS_FADE : 0.0f;
	fade[1] = row_top + tall->row_height > top + tall_rows_bottom(tall) - tall->rows_y ? (real)TALL_ROWS_FADE : 0.0f;
	return TRUE;
}

void menu_shape_caret(real x, real y0, real y1, real width, pixel32 color);
void menu_shape_rounded_box(real x0, real y0, real x1, real y1, real radius, real edge, pixel32 fill,
	pixel32 color);
void menu_shape_shaded_box(real x0, real y0, real x1, real y1, real radius, real edge, pixel32 top, pixel32 bottom,
	pixel32 color);

/* port: a table scrolling by the pixel: its thumb at its rows' right, while
its rows are more than its window (drawn with the body, under the rows) */
/* port: a list pop-up's box, in the boxes' units: about its rows and its
buttons, room for the thumb at its right (M7 items 15 and 19); as wide as
the wider of its rows and its buttons, which are both in the middle */
static void tall_list_box(struct screen_tall const *tall, real *x0, real *y0, real *x1, real *y1)
{
	real left = (real)MIN(tall->list_x, 320 - tall->list_buttons / 2);
	real right = (real)MAX(tall->list_x + tall->list_width + tall->list_thumb, 320 + (tall->list_buttons + 1) / 2);

	*x0 = left - TALL_LIST_PAD;
	*y0 = (real)tall->rows_y - TALL_LIST_PAD;
	*x1 = right + TALL_LIST_PAD;
	*y1 = (real)tall->list_foot + TALL_LIST_PAD;
}

void menu_shape_triangle(real x0, real y0, real x1, real y1, real x2, real y2, pixel32 color);

static void tall_scroll_draw(struct screen_tall *tall, struct widget_instance const *widget, point2d offset)
{
	struct screen_box *row_box, *body_box, *parent;
	real most, track, top, height, x, y;

	/* port: (a list pop-up's box, under its rows and its buttons: the pause
	menu's (M7 item 15), room for the thumb at its right) */
	if (tall->listing && widget == tall->body && (body_box = tall_box_of(tall, tall->body)) != NULL)
	{
		real x0, y0, x1, y1;

		parent = body_box->parent != NONE ? &tall->boxes[body_box->parent] : NULL;
		tall_list_box(tall, &x0, &y0, &x1, &y1);
		x = (real)(offset.x - (parent ? parent->at_x : 0));
		y = (real)(offset.y - (parent ? parent->at_y : 0));
		menu_shape_shaded_box(x + x0, y + y0, x + x1, y + y1, TALL_LIST_RADIUS, TALL_PLATE_EDGE,
			(pixel32)TALL_LIST_TOP, (pixel32)TALL_LIST_FOOT, (pixel32)TALL_PLATE_RING);
	}
	if (widget != tall->body || !tall_thumb_place(tall, &x, &top, &height, &track) ||
		!(body_box = tall_box_of(tall, tall->body)))
		return;
	parent = body_box->parent != NONE ? &tall->boxes[body_box->parent] : NULL;
	x += (real)(offset.x - (parent ? parent->at_x : 0));
	y = (real)(offset.y + tall->rows_y - (parent ? parent->at_y : 0)) + top;
	menu_shape_caret(x, y, y + height, TALL_THUMB_WIDTH + (TALL_THUMB_WIDE - TALL_THUMB_WIDTH) * tall->thumb_wide,
		(pixel32)TALL_THUMB_COLOR);
	/* port: (the autoscroll's anchor: a ring, an arrow above it and one
	below, the thumb's colour; feedback 2026-11-24-b) */
	if (tall->auto_on)
	{
		real ax = (real)(offset.x + tall->auto_x - (parent ? parent->at_x : 0));
		real ay = (real)(offset.y + tall->auto_y - (parent ? parent->at_y : 0));
		real r = TALL_AUTO_MARK;

		menu_shape_rounded_box(ax - r, ay - r, ax + r, ay + r, r, 1.5f, (pixel32)0x00000000UL, (pixel32)TALL_THUMB_COLOR);
		menu_shape_triangle(ax, ay - r - 6.0f, ax - 4.0f, ay - r - 2.0f, ax + 4.0f, ay - r - 2.0f,
			(pixel32)TALL_THUMB_COLOR);
		menu_shape_triangle(ax, ay + r + 6.0f, ax + 4.0f, ay + r + 2.0f, ax - 4.0f, ay + r + 2.0f,
			(pixel32)TALL_THUMB_COLOR);
	}
}

/* a table's lanes: each its title (its label's words, in its tone's
colour) and its detail; a lane whose label has no value gone, its panel's
place the lane's before it's (the panel across them all for one lane) */
static void tall_lanes_frame(struct screen_tall *tall)
{
	short lane, shown = 0;

	for (lane = 0; lane < tall->lanes; lane++)
	{
		struct menu_screen_block const *block = tall->lane_blocks[lane];
		char text[MENU_SCREEN_MAXIMUM_TEXT];
		char tone_text[16];
		boolean titled = block && tall_text(tall, block->label, text, sizeof(text));
		short tone = (short)lane;

		if (block && block->tone)
			tone = (short)atoi(block->tone[0] >= '0' && block->tone[0] <= '9' ? block->tone :
				tall_binding(tall, block->tone, tone_text, sizeof(tone_text)));
		shown += titled;
		visible_set_safe(tall->lane_titles[lane], titled);
		visible_set_safe(tall->lane_panels[lane], titled && tone < 2);
		if (tall->lane_panels[lane])
			tall->lane_panels[lane]->animation.current_frame_index = (short)MIN(MAX(tone, 0), 1);
		if (titled)
		{
			tall_text_set(tall->lane_titles[lane], text);
			tall_color(tall, tall->lane_titles[lane], tone == 0 ? TALL_LANE_RED : tone == 1 ? TALL_LANE_BLUE : 0);
		}
		if (tall->lane_details[lane])
		{
			boolean detailed = block && block->empty && tall_text(tall, block->empty, text, sizeof(text)) && text[0];

			tall->lane_details[lane]->visible = detailed;
			if (detailed)
				tall_text_set(tall->lane_details[lane], text);
		}
	}
	/* (one lane titled, or a lane of no team's: the panel across them) */
	{
		boolean span = shown < tall->lanes;

		for (lane = 0; lane < tall->lanes && !span; lane++)
			span = tall->lane_panels[lane] && !tall->lane_panels[lane]->visible;
		visible_set_safe(tall->lane_span, span);
		for (lane = 0; lane < tall->lanes && span; lane++)
			visible_set_safe(tall->lane_panels[lane], FALSE);
	}
}

/* a panel's choice: moved up by the lines gone before it, its value's
words, dimmed (and passed over by the focus) while its dim has a value */
static void tall_choice_frame(struct screen_tall *tall, struct screen_line *line, short lift)
{
	struct menu_screen_block const *block = line->block;
	struct widget_instance *parts[4];
	char text[MENU_SCREEN_MAXIMUM_TEXT * 2];
	char dim[MENU_SCREEN_MAXIMUM_TEXT];
	boolean dimmed = block->dim && tall_binding(tall, block->dim, dim, sizeof(dim))[0];
	short index;

	parts[0] = line->label;
	parts[1] = line->value;
	parts[2] = line->arrows[0];
	parts[3] = line->arrows[1];
	{
		struct screen_box *box = tall_box_of(tall, line->widget);
		short moved = (short)(line->y - lift - (box ? box->y : 0));

		if (box)
			box->y = (short)(box->y + moved);
		for (index = 0; index < 4; index++)
		{
			struct screen_box *part = tall_box_of(tall, parts[index]);

			if (part)
				part->y = (short)(part->y + moved);
		}
	}
	line->widget->visible = TRUE;
	visible_set_safe(line->label, TRUE);
	line->widget->disabled = dimmed;
	line->widget->alpha_modifier = dimmed ? 0.4f : 1.0f;
	for (index = 0; index < 4; index++)
	{
		if (parts[index])
			parts[index]->alpha_modifier = dimmed ? 0.4f : 1.0f;
	}
	if (line->value && tall_text(tall, block->hints[0], text, sizeof(text)))
	{
		unsigned short wide_text[MENU_SCREEN_MAXIMUM_TEXT * 2];

		tall_utf16(text, wide_text, NUMBEROF(wide_text));
		pc_menu_text_fit(line->value, wide_text, (short)(tall_width(tall, line->value) - 2 * (PANEL_CHOICE_ARROW + 2)));
	}
	if (dimmed && tall->body->focused_child == line->widget)
		tall->body->focused_child = NULL;
}

/* the chat: its newest lines (as many as it has places), each its name in
its colour and its words after it; the line typed in its place with the
caret (or the source's prompt), lit while it has the focus */
static void tall_chat_frame(struct screen_tall *tall)
{
	struct menu_chat_line lines[TALL_MAXIMUM_CHAT_LINES];
	short shown = tall->chat ? (short)MIN(tall->chat->lines, TALL_MAXIMUM_CHAT_LINES) : 0;
	short count = 0, line, first;
	boolean visible = tall->chat && tall_shown(tall, tall->chat);
	int keyboard = FALSE;
	char const *typed = NULL;

	if (!tall->chat)
		return;
	visible_set_safe(tall->chat_panel, visible);
	visible_set_safe(tall->chat_input, visible);
	if (tall->chat_input)
		tall->chat_input->disabled = !visible;
	if (visible && tall->chat_source)
	{
		count = tall->chat_source->lines(lines, TALL_MAXIMUM_CHAT_LINES);
		typed = tall->chat_source->typed(&keyboard);
	}
	first = (short)MAX(0, count - shown);
	for (line = 0; line < shown; line++)
	{
		struct menu_chat_line const *said = first + line < count ? &lines[first + line] : NULL;
		struct widget_instance *name = tall->chat_names[line], *words = tall->chat_texts[line];
		short name_width = 0;

		visible_set_safe(name, visible && said && said->name[0]);
		visible_set_safe(words, visible && said);
		if (!said || !words)
			continue;
		if (name && said->name[0])
		{
			unsigned short spoken[MENU_TABLE_BADGE_LENGTH * 2 + 2];
			short letter;

			for (letter = 0; said->name[letter] && letter < MENU_TABLE_BADGE_LENGTH * 2; letter++)
				spoken[letter] = said->name[letter];
			spoken[letter++] = ':';
			spoken[letter] = 0;
			name_width = pc_menu_text_fit(name, spoken, 0);
			tall_color(tall, name, said->color);
		}
		{
			struct screen_box *box = tall_box_of(tall, words), *name_box = tall_box_of(tall, name);

			if (box && name_box)
				box->x = (short)(name_box->x + (name_width ? name_width + TALL_CHAT_NAME_GAP : 0));
			pc_menu_text_fit(words, said->text, (short)(tall_width(tall, words) - (name_width ? name_width +
				TALL_CHAT_NAME_GAP : 0)));
			if (!said->name[0])
				tall_color(tall, words, said->color);
			else
				tall_color(tall, words, 0);
		}
	}
	if (tall->chat_input && visible)
	{
		boolean focused = tall->body->focused_child == tall->chat_input;
		char text[MENU_SCREEN_MAXIMUM_TEXT];

		if (typed)
			pc_menu_text_field_show(tall->chat_input, typed, TRUE);
		else
		{
			char const *prompt = tall->chat_source && tall->chat_source->prompt ? tall->chat_source->prompt() : "";

			snprintf(text, sizeof(text), "%s", prompt ? prompt : "");
			tall_text_set(tall->chat_input, text);
		}
		tall->chat_input->animation.current_frame_index = (short)(focused || typed);
	}
}

/* whether a panel's line is shown now: its if (a picture's frame too) has
a value */
static boolean tall_line_shown(struct screen_tall *tall, struct screen_line const *line)
{
	char value[MENU_SCREEN_MAXIMUM_TEXT];

	if (line->block->condition && !tall_shown(tall, line->block))
		return FALSE;
	/* (a pill: while a pill of its row has words) */
	if (line->block->kind == MENU_SCREEN_PILL)
	{
		long index;

		for (index = 0; index < tall->line_count; index++)
		{
			struct screen_line const *other = &tall->lines[index];

			if (other->panel == line->panel && other->block->kind == MENU_SCREEN_PILL &&
				other->block->parent == line->block->parent && other->most == line->most &&
				tall_text(tall, other->block->label, value, sizeof(value)) && value[0])
			{
				return TRUE;
			}
		}
		return FALSE;
	}
	return line->block->kind != MENU_SCREEN_PICTURE || tall_binding(tall, line->block->value, value, sizeof(value))[0];
}

/* the first of a panel's (a choice, else a button) the focus can take,
NULL if none */
static struct widget_instance *tall_panel_first(struct screen_tall *tall, short panel)
{
	long index;

	for (index = 0; index < tall->line_count; index++)
	{
		struct screen_line const *line = &tall->lines[index];

		if (line->panel == panel && line->block->kind == MENU_SCREEN_CHOICE && line->widget && line->widget->visible &&
			!line->widget->disabled)
		{
			return line->widget;
		}
	}
	for (index = 0; index < tall->panels[panel].button_count; index++)
	{
		if (tall->panels[panel].bars[index] && tall->panels[panel].bars[index]->visible)
			return tall->panels[panel].bars[index];
	}
	return NULL;
}

/* the room a panel's texts leave now (each line's spare): their lines
they do not fill, where the panel has a picture to take it (the lobby's
next game: a host's with bots, whose panel is full, has its map's picture
where its status is a line); else none, the panel as made */
static short tall_panel_spare(struct screen_tall *tall, short shown_panel)
{
	boolean touch = ui_widget_port_touch_menus() != 0;
	boolean picture = FALSE;
	short spare = 0;
	long index;

	for (index = 0; index < tall->line_count; index++)
	{
		struct screen_line const *line = &tall->lines[index];

		picture |= line->panel == shown_panel && line->block->kind == MENU_SCREEN_PICTURE &&
			tall_line_shown(tall, line);
	}
	for (index = 0; index < tall->line_count; index++)
	{
		struct screen_line *line = &tall->lines[index];
		struct menu_screen_block const *block = line->block;
		short lines = touch ? block->touch_lines : block->lines;
		char text[MENU_SCREEN_MAXIMUM_TEXT * 2];
		unsigned short wide_text[MENU_SCREEN_MAXIMUM_TEXT * 2];
		short used;

		line->spare = 0;
		if (!picture || line->panel != shown_panel || !line->widget || lines <= 1 ||
			(block->kind != MENU_SCREEN_PANEL_TEXT && block->kind != MENU_SCREEN_PANEL_HEADING) ||
			!tall_line_shown(tall, line) || !tall_text(tall, block->label, text, sizeof(text)) || !text[0])
		{
			continue;
		}
		tall_utf16(text, wide_text, NUMBEROF(wide_text));
		used = pc_menu_text_lines(line->widget, wide_text, tall_width(tall, line->widget), lines);
		if (used > 0 && used < lines)
			line->spare = (short)(line->room / lines * (lines - used));
		spare = (short)(spare + line->spare);
	}
	return spare;
}

/* the panels: the first whose if has a value shown (its picture, lines,
buttons and Spartan), the others' hidden. Its lines: each its binding's
words (a heading's and a text's wrapped to their lines), shown while they
have some; one whose if has none gone, those after it moved up into its
room; a picture as tall as the room the panel's lines and buttons leave
it, at most its height (gone below PANEL_PICTURE_LEAST). As another panel
than the first is shown, the focus goes to its first choice or button, and
back where it was as the first comes again */
/* the lines a table of plates' panel's text takes past its own (none but
the panel's last shown line): as many as the room under the panel's lines,
over its foot, holds; its box made as tall again (as made, none) */
static short tall_panel_more(struct screen_tall *tall, struct screen_line *line, short shown_panel, short room)
{
	short lines = line->block->lines, line_height = lines > 2 ? PANEL_LONG_LINE : PANEL_TEXT_LINE, more = 0;
	struct screen_box *box = tall_box_of(tall, line->widget);
	long index;

	for (index = (long)(line - tall->lines) + 1; index < tall->line_count; index++)
	{
		if (tall->lines[index].panel == shown_panel && tall->lines[index].widget &&
			tall_line_shown(tall, &tall->lines[index]))
		{
			room = 0;
		}
	}
	if (room > 0)
		more = (short)(room / line_height);
	if (box)
		box->height = (short)(line->room + more * line_height);
	return more;
}

static void tall_panel_frame(struct screen_tall *tall, struct screen_open *open)
{
	boolean touch = ui_widget_port_touch_menus() != 0;
	short lift = 0, shown_panel = NONE, room = 0;
	long index;

	for (index = 0; index < tall->panel_count && shown_panel == NONE; index++)
	{
		if (!tall->panels[index].block->condition || tall_shown(tall, tall->panels[index].block))
			shown_panel = (short)index;
	}
	for (index = 0; index < tall->panel_count; index++)
		visible_set_safe(tall->panels[index].widget, index == shown_panel);
	tall->panel_scale = 1.0f;
	if (shown_panel != NONE)
		tall->panel_widget = tall->panels[shown_panel].widget;
	/* (the room the shown panel's lines leave over its buttons shown: its
	pictures' to take) */
	if (shown_panel != NONE)
	{
		struct screen_panel const *panel = &tall->panels[shown_panel];
		short buttons_top = NONE, gone = 0;

		for (index = 0; index < panel->button_count; index++)
		{
			if (panel->bars[index] && tall_shown(tall, panel->buttons[index].block))
			{
				struct screen_box const *bar = tall_box_of(tall, panel->bars[index]);

				buttons_top = (short)(buttons_top == NONE ? bar->y : MIN(buttons_top, bar->y));
			}
		}
		if (buttons_top == NONE)
		{
			struct screen_box const *box = tall_box_of(tall, panel->widget);

			buttons_top = (short)(box->y + box->height - TALL_PANEL_BUTTON_FOOT + PANEL_BUTTON_GAP);
		}
		for (index = 0; index < tall->line_count; index++)
		{
			if (tall->lines[index].panel == shown_panel && !tall_line_shown(tall, &tall->lines[index]))
				gone = (short)(gone + tall->lines[index].room);
		}
		gone = (short)(gone + tall_panel_spare(tall, shown_panel));
		room = (short)(buttons_top - PANEL_BUTTON_GAP - (panel->lines_bottom - gone));
	}
	for (index = 0; index < open->spartan_count; index++)
	{
		if (index != tall->lineup_spartan)
			open->spartans[index].shown = FALSE;
	}
	for (index = 0; index < tall->line_count; index++)
	{
		struct screen_line *line = &tall->lines[index];
		struct menu_screen_block const *block = line->block;
		char text[MENU_SCREEN_MAXIMUM_TEXT * 2];
		unsigned short wide_text[MENU_SCREEN_MAXIMUM_TEXT * 2];
		boolean shown;

		if (!line->widget)
			continue;
		/* (another panel's: hidden) */
		if (line->panel != shown_panel)
		{
			line->widget->visible = FALSE;
			visible_set_safe(line->label, FALSE);
			if (block->kind == MENU_SCREEN_CHOICE)
				line->widget->disabled = TRUE;
			continue;
		}
		/* (a line whose if has no value is gone, the lines after it moved
		up into its room; one whose text has none keeps its room) */
		if (!tall_line_shown(tall, line))
		{
			line->widget->visible = FALSE;
			if (block->kind == MENU_SCREEN_CHOICE)
				line->widget->disabled = TRUE;
			lift = (short)(lift + line->room);
			continue;
		}
		if (block->kind == MENU_SCREEN_CHOICE)
		{
			tall_choice_frame(tall, line, lift);
			continue;
		}
		/* (a picture: as tall as its room, at most its height; a Spartan's
		line: shown, its Spartan placed in the middle of the panel by
		tall_frame) */
		if (block->kind == MENU_SCREEN_PICTURE || block->kind == MENU_SCREEN_SPARTAN)
		{
			struct screen_box *box = tall_box_of(tall, line->widget);
			short height = line->most;

			if (block->kind == MENU_SCREEN_PICTURE)
			{
				char frame[16];

				height = (short)MIN(line->most, line->most + MIN(room, 0));
				if (height < PANEL_PICTURE_LEAST)
				{
					line->widget->visible = FALSE;
					lift = (short)(lift + line->room);
					continue;
				}
				line->widget->animation.current_frame_index =
					(short)atoi(tall_binding(tall, block->value, frame, sizeof(frame)));
				line->widget->visible = TRUE;
			}
			else if (line->spartan != NONE)
				open->spartans[line->spartan].shown = TRUE;
			if (box)
			{
				box->y = (short)(line->y - lift);
				box->height = height;
				box->width = (short)(height * line->width / MAX(line->most, 1));
			}
			lift = (short)(lift + line->most - height);
			continue;
		}
		{
			struct screen_box *box = tall_box_of(tall, line->widget);
			struct screen_box *label = line->label ? tall_box_of(tall, line->label) : NULL;

			if (box)
				box->y = (short)(line->y - lift);
			if (label)
				label->y = (short)(line->y + PANEL_PAIR_LABEL_Y - lift);
		}
		shown = tall_text(tall, block->kind == MENU_SCREEN_PAIR ? block->hints[0] : block->label, text, sizeof(text)) &&
			text[0];
		line->widget->visible = shown;
		if (line->label)
			line->label->visible = shown;
		if (!shown)
			continue;
		tall_utf16(text, wide_text, NUMBEROF(wide_text));
		switch (block->kind)
		{
		case MENU_SCREEN_PANEL_HEADING:
		case MENU_SCREEN_PANEL_TEXT:
		{
			short lines = touch ? block->touch_lines : block->lines;

			/* (a table of plates' panel's last text: its lines on down
			through the room left over its foot, as many as fit, never
			cut: tall_panel_more) */
			if (tall->plates && !touch && block->kind == MENU_SCREEN_PANEL_TEXT)
			{
				short width = tall_width(tall, line->widget), line_height = block->lines > 2 ? PANEL_LONG_LINE :
					PANEL_TEXT_LINE;
				struct screen_box const *box = tall_box_of(tall, line->widget);

				lines = (short)(lines + tall_panel_more(tall, line, shown_panel, room));
				/* (at the one size: as many lines as the box holds at it,
				laid as much the wider) */
				if (box)
				{
					lines = (short)MAX(lines, (real)box->height / ((real)line_height * TALL_PANEL_TEXT_STEP));
					width = (short)((real)width / TALL_PANEL_TEXT_STEP);
					tall->panel_scale = TALL_PANEL_TEXT_STEP;
					tall->panel_text_tag = line->widget->definition_tag_index;
				}
				pc_menu_text_wrap(line->widget, wide_text, width, lines);
			}
			else
				pc_menu_text_wrap(line->widget, wide_text, tall_width(tall, line->widget), lines);
			lift = (short)(lift + line->spare);
			break;
		}
		case MENU_SCREEN_PAIR:
			pc_menu_text_fit(line->widget, wide_text, (short)(tall_width(tall, line->widget) - PANEL_PAIR_LABEL_WIDTH));
			break;
		case MENU_SCREEN_PILL:
		{
			char tone[16];

			tall_text_set(line->widget, text);
			line->widget->animation.current_frame_index = 0;
			if (block->tone && block->tone[0] >= '0' && block->tone[0] <= '9')
				line->widget->animation.current_frame_index = (short)atoi(block->tone);
			else if (block->tone)
				line->widget->animation.current_frame_index = (short)atoi(tall_binding(tall, block->tone, tone,
					sizeof(tone)));
			break;
		}
		default:
			tall_text_set(line->widget, text);
			break;
		}
	}
	for (index = 0; index < tall->panel_count; index++)
	{
		struct screen_panel *panel = &tall->panels[index];
		long button;

		for (button = 0; button < panel->button_count; button++)
		{
			struct screen_prompt *prompt = &panel->buttons[button];
			boolean shown = index == shown_panel && tall_shown(tall, prompt->block);

			if (!panel->bars[button])
				continue;
			panel->bars[button]->visible = shown;
			panel->bars[button]->disabled = !shown;
			/* (its words again: they may have bindings, START GAME's countdown) */
			if (shown && prompt->widget)
			{
				char label[MENU_SCREEN_MAXIMUM_TEXT];
				char text[MENU_SCREEN_MAXIMUM_TEXT];
				/* (the panel's last outlined (tall_build_panel): its key while
				it has the focus) */
				boolean plain = touch || button < panel->button_count - 1 ||
					!(prompt->filled || tall->body->focused_child == panel->bars[button]);

				tall_text(tall, prompt->block->label, label, sizeof(label));
				snprintf(text, sizeof(text), plain ? "%s%s" : "%s %s", plain ? "" : tall_key_picture(prompt->key), label);
				tall_text_set(prompt->widget, text);
			}
		}
	}
	/* (another panel shown: the focus to it, and back) */
	if (shown_panel != tall->panel_shown)
	{
		struct widget_instance *focused = tall->body->focused_child;

		if (tall->panel_shown != NONE && shown_panel > 0)
		{
			struct widget_instance *first = tall_panel_first(tall, shown_panel);

			if (tall->panel_shown == 0)
				tall->panel_focus_before = focused;
			if (first)
				tall_focus(tall->body, first);
		}
		else if (tall->panel_shown > 0 && shown_panel == 0 && tall->panel_focus_before &&
			tall->panel_focus_before->visible && !tall->panel_focus_before->disabled)
		{
			tall_focus(tall->body, tall->panel_focus_before);
		}
		tall->panel_shown = shown_panel;
	}
}

/* the bar's prompts: shown as their ifs say (their words again, which may
have bindings) */
static void tall_bar_frame(struct screen_tall *tall)
{
	boolean touch = ui_widget_port_touch_menus() != 0;
	long index;

	for (index = 0; index < tall->prompt_count; index++)
	{
		struct screen_prompt *prompt = &tall->prompts[index];
		char label[MENU_SCREEN_MAXIMUM_TEXT];
		char text[MENU_SCREEN_MAXIMUM_TEXT];

		if (!prompt->widget)
			continue;
		/* (a key-only button's key works, but it is never drawn: M6 item 7) */
		prompt->widget->visible = !prompt->block->key_only && tall_shown(tall, prompt->block);
		tall_text(tall, prompt->block->label, label, sizeof(label));
		snprintf(text, sizeof(text), touch ? "%s%s" : "%s %s", touch ? "" : tall_key_picture(prompt->key), label);
		/* (a table of plates' with the keyboard's prompts: its words alone, in
		its pill, as CE's; the key stays bound: tall_pill_draw) */
		if (tall->plates && !touch && halo_keyboard_prompts())
			snprintf(text, sizeof(text), "%s", label);
		tall_text_set(prompt->widget, text);
	}
	tall_focus_off_hidden(tall->bar);
	/* (no prompt lit while the focus is not on the bar: a column list lights
	its focused child as it updates, ui_widget.c's column_list_update, which
	it does on the focus's path alone, so the one lit last stayed lit as the
	focus left the bar) */
	if (tall->bar && tall->body->focused_child != tall->bar)
	{
		struct widget_instance *child;

		for (child = tall->bar->child; child; child = child->next)
		{
			if (child->animation.number_of_sprite_frames == 2)
				child->animation.current_frame_index = 0;
		}
	}
	if (tall->header_button.widget)
	{
		char label[MENU_SCREEN_MAXIMUM_TEXT];
		char text[MENU_SCREEN_MAXIMUM_TEXT];
		boolean shown = tall_shown(tall, tall->header_button.block);

		tall->header_button.widget->visible = shown;
		tall->header_bar->visible = shown;
		tall->header_bar->disabled = !shown;
		tall_text(tall, tall->header_button.block->label, label, sizeof(label));
		snprintf(text, sizeof(text), "%s %s", tall_key_picture(tall->header_button.key), label);
		tall_text_set(tall->header_button.widget, text);
		/* (lit while the d-pad, the stick or the pointer has it, as the
		table's button) */
		tall->header_button.widget->animation.current_frame_index = (short)(tall->body->focused_child == tall->header_bar);
		if (!shown && tall->body->focused_child == tall->header_bar)
			tall->body->focused_child = NULL;
	}
}

/* the lineup's places' names: each place's (its names' binding's line)
under its Spartan, centred under its feet (lower or higher as its place
stands: menu_spartan_feet_lower) in the line under the Spartans, as wide as
its place (cut short where it is wider), in its team's colour (red's,
blue's; white without teams); an empty place's ("-", or no name) none, nor
any where no Spartan is drawn */
static void tall_lineup_names_frame(struct screen_tall *tall, struct screen_open *open)
{
	struct screen_spartan const *spartan;
	struct menu_screen_block const *block;
	char colors[MENU_SCREEN_MAXIMUM_TEXT], names[MENU_SCREEN_MAXIMUM_TEXT];
	char const *color = colors, *name = names;
	short place;

	if (tall->lineup_spartan == NONE || !tall->lineup_names_binding)
		return;
	spartan = &open->spartans[tall->lineup_spartan];
	block = &spartan->block;
	tall_binding(tall, block->value, colors, sizeof(colors));
	tall_binding(tall, tall->lineup_names_binding, names, sizeof(names));
	/* (the places as screen_spartan_frame counts them: its colors' words) */
	{
		short places = 0;
		char const *word = colors;

		while (*word && places < spartan->places)
		{
			while (*word == ' ')
				word++;
			if (!*word)
				break;
			while (*word && *word != ' ')
				word++;
			places++;
		}
		for (place = 0; place < MAXIMUM_MENU_SPARTAN_PLACES; place++)
		{
			struct widget_instance *widget = tall->lineup_names[place];
			struct screen_box *box = tall_box_of(tall, widget);
			char line[MENU_SCREEN_MAXIMUM_TEXT];
			unsigned short text[MENU_SCREEN_MAXIMUM_TEXT];
			long length = 0, word_length = 0;
			boolean shown;

			/* (this place's color's word and name's line, and on to the next's) */
			while (*color == ' ')
				color++;
			while (color[word_length] && color[word_length] != ' ')
				word_length++;
			while (name[length] && name[length] != '\n')
				length++;
			length = MIN(length, (long)sizeof(line) - 1);
			memcpy(line, name, (size_t)length);
			line[length] = 0;
			shown = box && place < places && spartan->shown && menu_spartan_available() && line[0] &&
				!(word_length == 1 && color[0] == '-');
			visible_set_safe(widget, shown);
			if (shown)
			{
				real width = (real)block->box_width / (real)places;
				real middle = (real)block->box_x + width * ((real)place + 0.5f);
				real feet = (real)(block->box_y + block->box_height) +
					(real)block->box_height * menu_spartan_feet_lower((short)(spartan->first + place), spartan->places > 1);

				box->width = (short)MAX(width - TALL_LINEUP_NAME_GAP, 8.0f);
				box->at_x = (short)(middle - (real)box->width * 0.5f);
				box->at_y = (short)(feet + 0.5f);
				widget->horizontal_offset = (short)(box->at_x - (box->parent != NONE ? tall->boxes[box->parent].at_x : 0));
				widget->vertical_offset = (short)(box->at_y - (box->parent != NONE ? tall->boxes[box->parent].at_y : 0));
				tall_utf16(line, text, NUMBEROF(text));
				pc_menu_text_fit(widget, text, box->width);
				tall_color(tall, widget, word_length == 3 && !strncmp(color, "red", 3) ? TALL_LANE_RED :
					word_length == 4 && !strncmp(color, "blue", 4) ? TALL_LANE_BLUE : 0);
			}
			color += word_length;
			name += length;
			if (*name == '\n')
				name++;
		}
	}
}

static void tall_titles_passed(struct screen_tall *tall);

static void tall_frame(struct screen_open *open)
{
	struct screen_tall *tall = tall_of(open);
	struct widget_instance *screen = open->widget;
	struct widget_instance *focused;

	if (!tall)
		return;
	tall_bar_arrange(tall);
	tall_place(tall, screen);
	if (tall->detail)
	{
		char text[MENU_SCREEN_MAXIMUM_TEXT];
		char shorter[MENU_SCREEN_MAXIMUM_TEXT];
		char forms[2 * MENU_SCREEN_MAXIMUM_TEXT];
		unsigned short wide_forms[2 * MENU_SCREEN_MAXIMUM_TEXT];
		short width = tall_width(tall, tall->detail);
		unsigned short *form;
		long index;

		/* (its words, then its fallback's shorter forms, each on a line of
		its own: the first that fits its place shown, else the last cut
		short with "...") */
		tall_text(tall, tall->header->empty, text, sizeof(text));
		if (tall_text(tall, tall->header->source, shorter, sizeof(shorter)) && shorter[0])
			snprintf(forms, sizeof(forms), "%s\n%s", text, shorter);
		else
			snprintf(forms, sizeof(forms), "%s", text);
		tall_utf16(forms, wide_forms, NUMBEROF(wide_forms));
		form = wide_forms;
		for (;;)
		{
			unsigned short *end = form;

			while (*end && *end != '\n')
				end++;
			if (!*end)
				break;
			*end = 0;
			if (pc_menu_text_width(tall->detail, form) <= width)
				break;
			form = end + 1;
		}
		pc_menu_text_fit(tall->detail, form, width);
		/* (a click on it only while it has words and View does something:
		else View would go back) */
		tall->detail->disabled = TRUE;
		for (index = 0; form[0] && index < tall->prompt_count; index++)
		{
			struct menu_screen_block const *block = tall->prompts[index].block;

			if (block && block->key && !strcmp(block->key, "view") && block->action && tall_shown(tall, block))
				tall->detail->disabled = FALSE;
		}
		/* port: (white while the pointer is over it, as a link it is; user
		2026-11-24 item 22) */
		tall_color(tall, tall->detail, tall_detail_over(tall) ? 0xFFFFFFFFUL : 0);
		tall_detail_key_frame(tall);
	}
	if (open->header)
	{
		char text[MENU_SCREEN_MAXIMUM_TEXT];

		tall_text(tall, tall->header->label, text, sizeof(text));
		tall_text_set(open->header, text);
		/* (the words its glow is measured on: tall_title_glow) */
		snprintf(tall->title_text, sizeof(tall->title_text), "%s", text);
		open->header->horizontal_offset = (short)(screen->horizontal_offset - ui_widget_port_past_move() / 2 +
			(tall->plates ? TALL_PLATE_TITLE_SHIFT : 0));
	}
	tall_tabs_frame(tall);
	tall_searches_frame(tall);
	if (tall->table)
	{
		tall_titles_frame(tall);
		tall_rows_frame(tall, screen);
	}
	tall_panel_frame(tall, open);
	tall_chat_frame(tall);
	tall_bar_frame(tall);
	/* (the focus back to the body once the pointer is not what gave another
	part it: the d-pad steps the body, the band's button among its blocks) */
	if (screen->focused_child != tall->body && !ui_widget_port_pointer_focused())
		screen->focused_child = tall->body;
	tall_titles_passed(tall);
	/* (the focus off what cannot have it: the first row, else the bar) */
	focused = tall->body->focused_child;
	if (tall->focus_waiting && focused != tall->bar)
		tall->focus_waiting = FALSE;
	if (!focused || !focused->visible || focused->disabled || tall->focus_waiting)
	{
		short row;

		for (row = 0; row < tall->row_count && !(tall->rows[row].row && tall->rows[row].row->visible); row++)
			;
		if (row < tall->row_count && (row == 0 || tall->lanes > 1))
		{
			tall_focus(tall->body, tall->rows[row].row);
			tall->focus_waiting = FALSE;
		}
		else if (tall->bar && focused != tall->bar)
		{
			tall_focus(tall->body, tall->bar);
			tall->focus_waiting = tall->lanes > 1;
		}
	}
	tall_place(tall, screen);
	if (tall->table)
		tall_rows_offsets(tall);
	/* (the panel's Spartan and pictures: in the middle of the panel as wide
	as it is now, at their lines' places; the Spartan in its color now) */
	if (tall->panel_widget)
	{
		struct screen_box *panel = tall_box_of(tall, tall->panel_widget);
		long index;

		for (index = 0; panel && index < tall->line_count; index++)
		{
			struct screen_line const *line = &tall->lines[index];
			struct screen_box *picture = line->widget ? tall_box_of(tall, line->widget) : NULL;

			if (!picture || line->panel != tall->panel_shown || (line->block->kind != MENU_SCREEN_SPARTAN &&
				line->block->kind != MENU_SCREEN_PICTURE))
			{
				continue;
			}
			picture->at_x = (short)(panel->at_x + (tall_width(tall, tall->panel_widget) - picture->width) / 2);
			line->widget->horizontal_offset = (short)(picture->at_x -
				(picture->parent != NONE ? tall->boxes[picture->parent].at_x : 0));
			if (line->spartan != NONE)
			{
				struct menu_screen_block *block = &open->spartans[line->spartan].block;

				block->box_x = picture->at_x;
				block->box_y = picture->at_y;
				block->box_width = picture->width;
				block->box_height = picture->height;
			}
		}
	}
	/* (the lineup: across the table as wide as it is now, its feet at its
	foot) */
	if (tall->lineup_spartan != NONE && tall->lineup)
	{
		struct screen_box *lineup = tall_box_of(tall, tall->lineup);
		struct menu_screen_block *block = &open->spartans[tall->lineup_spartan].block;

		block->box_x = lineup->at_x;
		block->box_y = lineup->at_y;
		block->box_width = tall_width(tall, tall->lineup);
		/* (with names, the Spartans over their line: the lineup's height
		theirs and their names' together) */
		block->box_height = (short)(tall->lineup_height - (tall->lineup_names_binding ? TALL_LINEUP_NAME : 0));
		open->spartans[tall->lineup_spartan].shown = TRUE;
	}
	if (open->spartan_count)
		screen_spartan_frame(open, NONE);
	tall_lineup_names_frame(tall, open);
}

/* the chat's on-screen keyboard, where it is up: over the panel's lower
part (on a touchscreen, across the screen's foot over the bar), its keys'
place noted for taps (the screen's units: menu_spartan.c's) */
long halo_screen_width(void);

/* (port/linux/game/menu_shapes.c) */
void menu_shape_rounded_box(real x0, real y0, real x1, real y1, real radius, real edge, pixel32 fill,
	pixel32 color);
void menu_shape_triangle(real x0, real y0, real x1, real y1, real x2, real y2, pixel32 color);
void menu_shape_revert(real cx, real cy, real radius, real line, pixel32 color);
void menu_shape_pin(real cx, real cy, real radius, real line, pixel32 fill, pixel32 color);
void menu_shape_cut_set(real const *cut);
boolean menu_shape_cut_get(real *cut);
void menu_shape_cut_across_set(real const *cut);
void menu_shape_cut_across_fade_set(real const *fade);
void menu_shape_band(real x0, real y0, real x1, real y1, pixel32 top, pixel32 bottom);
void menu_shape_open_box(real x0, real y0, real x1, real y1, real radius, real edge, pixel32 fill, pixel32 color,
	unsigned short round);
void menu_shape_plasma_box(real x0, real y0, real x1, real y1, real radius, real edge, pixel32 fill, pixel32 color,
	unsigned short round);
struct menu_shape_arc
{
	real x, y, radius, from, to;
};
void menu_shape_plasma_path(struct menu_shape_arc const *arcs, short count, real edge, pixel32 fill, pixel32 color);
real menu_shape_pixel_at(real units);
real menu_shape_pixel_length(real units);
void menu_shape_glow(real x0, real y0, real x1, real y1, pixel32 color, real const *outset, real const *alpha,
	short count);
void menu_shape_open_picture(struct bitmap_data *bitmap, real x0, real y0, real x1, real y1, real u0, real v0,
	real u1, real v1, real radius, pixel32 color, unsigned short round);
void menu_shape_rounded_picture(struct bitmap_data *bitmap, real x0, real y0, real x1, real y1, real u0, real v0,
	real u1, real v1, real radius, pixel32 color);
struct bitmap_data *menu_shape_bitmap(char const *name, short frame);

/* a symbol cell's cap (Controller Layout's), drawn as its words' widget is,
under them: about its legend, as wide as it is tall or wider, round or
square, filled and edged in its fill */
static void tall_symbol_draw(struct screen_tall *tall, struct widget_instance const *widget, point2d offset)
{
	short row_index, column_index;

	for (row_index = 0; row_index < tall->row_count; row_index++)
	{
		struct screen_row_widgets const *row = &tall->rows[row_index];

		if (!row->row || !row->row->visible)
			continue;
		for (column_index = 0; column_index < tall->column_count; column_index++)
		{
			unsigned long fill = row->symbol_fill[column_index];
			real x, y, width, height;
			pixel32 argb;

			/* port: (a swatch before its words, item 10: ringed a shade
			darker so a dark one shows on the dark plate) */
			if (row->text[column_index] == widget && row->swatch[column_index] && widget->visible)
			{
				unsigned long swatch = row->swatch[column_index];

				x = (real)(offset.x + widget->horizontal_offset - TALL_SWATCH_ROOM);
				y = (real)(offset.y + widget->vertical_offset) + 0.5f * (real)(TALL_SYMBOL_TOP + TALL_SYMBOL_BOTTOM -
					TALL_SWATCH_SIZE);
				argb = (pixel32)((swatch & 0xFFUL) << 24 | swatch >> 8);
				menu_shape_rounded_box(x, y, x + (real)TALL_SWATCH_SIZE, y + (real)TALL_SWATCH_SIZE, TALL_SWATCH_RADIUS,
					1.0f, argb, (pixel32)0xB0FFFFFFUL);
			}
			if (row->text[column_index] != widget || !fill || !widget->visible)
				continue;
			x = (real)(offset.x + widget->horizontal_offset);
			y = (real)(offset.y + widget->vertical_offset);
			height = (real)(TALL_SYMBOL_BOTTOM - TALL_SYMBOL_TOP);
			width = MAX((real)row->symbol_width[column_index] + 2.0f * TALL_SYMBOL_INSET, height);
			argb = (pixel32)((fill & 0xFFUL) << 24 | fill >> 8);
			menu_shape_rounded_box(x - TALL_SYMBOL_INSET, y + TALL_SYMBOL_TOP, x - TALL_SYMBOL_INSET + width,
				y + TALL_SYMBOL_BOTTOM, row->symbol_shape[column_index] ? 3.0f : height * 0.5f, 1.0f, argb, argb);
		}
	}
}

/* a row's control cell's control (kind="control"), drawn as its words'
widget is, under them and its choices' words: segments in one ring split
by rules, the chosen one filled and ringed (C13); a bar filled to its value
between its arrows, ringed inside, a notch at its mark (D1c, C11); a pip
before its words, filled when on (C12) */
static void tall_plate_arrows(struct screen_row_widgets const *row, short column_index, real x0, real x1, real middle,
	boolean disabled, short hover);

static void tall_control_draw(struct screen_tall *tall, struct widget_instance const *widget, point2d offset)
{
	short row_index, column_index;

	for (row_index = 0; row_index < tall->row_count; row_index++)
	{
		struct screen_row_widgets const *row = &tall->rows[row_index];

		if (!row->row || !row->row->visible)
			continue;
		for (column_index = 0; column_index < tall->column_count; column_index++)
		{
			short control = row->control[column_index];
			boolean focused = row->control_focused[column_index] != 0;
			boolean disabled = row->control_disabled[column_index] != 0;
			struct screen_box const *box;
			short left, width;
			real x0, x1, y0, y1;
			pixel32 ring, fill, border;

			if (row->text[column_index] != widget || !widget->visible)
				continue;
			/* (its pill's capsule, filled, under the pill's words) */
			if (row->control_pill[column_index] && row->badge[column_index] && row->badge[column_index]->visible)
			{
				struct widget_instance const *badge = row->badge[column_index];
				real at = (real)(offset.x + badge->horizontal_offset);
				real top = (real)(offset.y + badge->vertical_offset);
				unsigned long alpha = disabled ? 0x55UL : 0xFFUL;

				menu_shape_rounded_box(at, top, at + (real)row->control_pill[column_index], top + 16.0f, 8.0f, 1.0f,
					(pixel32)((alpha * TALL_CONTROL_FILL_FOCUSED / 255UL) << 24 | TALL_CONTROL_BLUE),
					(pixel32)(alpha << 24 | TALL_CONTROL_BLUE));
			}
			if (control == MENU_TABLE_CONTROL_NONE && !row->control_spin[column_index])
				continue;
			box = tall_box_of(tall, widget);
			if (!box)
				continue;
			tall_control_span(row, column_index, &left, &width);
			x0 = (real)(offset.x + widget->horizontal_offset + left - box->at_x);
			x1 = x0 + (real)width;
			y0 = (real)(offset.y + widget->vertical_offset) +
				(real)(row->control_line[column_index] - TALL_CONTROL_HEIGHT) * 0.5f;
			y1 = y0 + (real)TALL_CONTROL_HEIGHT;
			ring = (pixel32)((unsigned long)((focused ? TALL_CONTROL_RING_FOCUSED : TALL_CONTROL_RING) /
				(disabled ? 3 : 1)) << 24 | TALL_CONTROL_BLUE);
			fill = (pixel32)((unsigned long)((focused ? TALL_CONTROL_FILL_FOCUSED : TALL_CONTROL_FILL) /
				(disabled ? 3 : 1)) << 24 | TALL_CONTROL_BLUE);
			border = ring;
			/* (a plate's: its arrows at its ends; its bar between them, its
			ring faint) */
			if (row->control_spin[column_index])
			{
				short hover = 0, pointer_x, pointer_y;

				/* (the arrow the pointer's click would take, on the row it
				focuses, lit: tall_control_arrow, user 2026-11-26 item 6) */
				if (focused && !disabled && ui_widget_port_pointer_focused() &&
					screen_pointer_at(&pointer_x, &pointer_y) && !tall_under_listing(tall) &&
					tall_rows_over(tall, pointer_x, pointer_y))
				{
					hover = tall_control_arrow(row, pointer_x);
				}
				tall_plate_arrows(row, column_index, x0, x1, (y0 + y1) * 0.5f, disabled, hover);
				x0 += (real)(TALL_PLATE_ARROW_ROOM - TALL_CONTROL_ARROW);
				x1 -= (real)(TALL_PLATE_ARROW_ROOM - TALL_CONTROL_ARROW);
				ring = (pixel32)(((unsigned long)ring >> 26) << 24 | TALL_CONTROL_BLUE);
				if (control == MENU_TABLE_CONTROL_NONE)
					continue;
			}
			if (control == MENU_TABLE_CONTROL_BAR)
			{
				short value = (short)PIN(row->control_value[column_index], 0, 1000);
				short mark = row->control_mark[column_index];
				real filled;

				x0 += (real)TALL_CONTROL_ARROW;
				x1 -= (real)TALL_CONTROL_ARROW;
				filled = x0 + (x1 - x0) * (real)value / 1000.0f;
				/* (filled to the value, none at its least: rounded at its
				start; M7 item 13: square at its end, rounded as the track's
				end only over the last 5% of the range, eased (goat_slider_corner):
				drawn as its square part and its end's, side by side) */
				if (value > 0)
				{
					real corner = goat_slider_corner((float)value, 0.0f, 1000.0f, TALL_CONTROL_RADIUS);
					real end = MAX(filled, x0 + 2.0f * TALL_CONTROL_RADIUS), joint = end - 2.0f * corner;

					menu_shape_open_box(x0, y0, joint, y1, TALL_CONTROL_RADIUS, 0.0f, fill, 0, 1 | 8);
					if (corner > 0.0f)
						menu_shape_open_box(joint, y0, end, y1, corner, 0.0f, fill, 0, 2 | 4);
				}
				/* (its track ringed; M7 item 13: a plate's too, its border at
				the ring's own strength) */
				menu_shape_rounded_box(x0, y0, x1, y1, TALL_CONTROL_RADIUS, 2.0f, 0,
					row->control_spin[column_index] ? border : ring);
				/* (M7 item 10: a plate's has no notch at its mark) */
				if (mark != NONE && !row->control_spin[column_index])
				{
					real at = x0 + (x1 - x0) * (real)PIN(mark, 0, 1000) / 1000.0f;
					pixel32 notch = (pixel32)((unsigned long)(TALL_CONTROL_NOTCH / (disabled ? 3 : 1)) << 24 |
						TALL_CONTROL_BLUE);

					at = PIN(at, x0 + 2.0f, x1 - 3.0f);
					menu_shape_rounded_box(at, y0 + 5.0f, at + 1.0f, y0 + 12.0f, 0.0f, 0.0f, notch, 0);
				}
				/* (its thumb at the value, as CE's sliders have it (user
				2026-11-26): stock Settings' slider_thumb, a light blue tab in a
				blue ring (tools/port_settings.py), the bar's height and a unit
				over it each side, kept inside the track; under the value's
				number, its ring alone, the number on the bar's own dark) */
				{
					struct widget_instance *words = row->choice[column_index][0];
					real centre = PIN(filled, x0 + TALL_SLIDER_THUMB_WIDTH * 0.5f,
						x1 - TALL_SLIDER_THUMB_WIDTH * 0.5f);
					real half = words && words->visible && words->parameters.text_box.text ?
						(real)pc_menu_text_width(words, (unsigned short const *)words->parameters.text_box.text) * 0.5f +
						TALL_CONTROL_INSET : 0.0f;
					boolean under = half > 0.0f && centre + TALL_SLIDER_THUMB_WIDTH * 0.5f > (x0 + x1) * 0.5f - half &&
						centre - TALL_SLIDER_THUMB_WIDTH * 0.5f < (x0 + x1) * 0.5f + half;
					unsigned long alpha = disabled ? 0x55UL : 0xFFUL;

					menu_shape_rounded_box(centre - TALL_SLIDER_THUMB_WIDTH * 0.5f, y0 - 1.0f,
						centre + TALL_SLIDER_THUMB_WIDTH * 0.5f, y1 + 1.0f, TALL_SLIDER_THUMB_RADIUS, 1.5f,
						under ? 0 : (pixel32)(alpha << 24 | TALL_SLIDER_THUMB),
						(pixel32)(alpha << 24 | TALL_CONTROL_CHOSEN_RING));
				}
			}
			else if (control == MENU_TABLE_CONTROL_SEGMENTS)
			{
				short count = row->control_count[column_index];
				short chosen = row->control_value[column_index];
				short segment;

				if (count < 2)
					continue;
				/* (the chosen one filled and ringed inside the ring) */
				if (chosen >= 0 && chosen < count)
				{
					real from = x0 + (x1 - x0) * (real)chosen / (real)count;
					real to = x0 + (x1 - x0) * (real)(chosen + 1) / (real)count;
					unsigned long alpha = disabled ? 0x55UL : 0xFFUL;

					menu_shape_rounded_box(from, y0, to, y1, chosen == 0 || chosen == count - 1 ?
						TALL_CONTROL_RADIUS : 0.0f, 2.0f, (pixel32)(alpha << 24 | TALL_CONTROL_CHOSEN),
						(pixel32)(alpha << 24 | TALL_CONTROL_CHOSEN_RING));
				}
				menu_shape_rounded_box(x0, y0, x1, y1, TALL_CONTROL_RADIUS, 1.0f, 0, ring);
				for (segment = 1; segment < count; segment++)
				{
					real at = x0 + (x1 - x0) * (real)segment / (real)count;

					menu_shape_rounded_box(at, y0 + 1.0f, at + 1.0f, y1 - 1.0f, 0.0f, 0.0f, ring, 0);
				}
				/* port: (its default marked by a dot under it, R540) */
				if (row->control_mark[column_index] >= 0 && row->control_mark[column_index] < count)
				{
					short mark = row->control_mark[column_index];
					real middle = x0 + (x1 - x0) * ((real)mark + 0.5f) / (real)count;
					real foot = y1 + TALL_CONTROL_DEFAULT_DOT_DROP;
					real dot = TALL_CONTROL_DEFAULT_DOT;

					menu_shape_rounded_box(middle - dot, foot - dot, middle + dot, foot + dot, dot, 0.0f,
						(pixel32)((TALL_CONTROL_DEFAULT_DOT_ALPHA / (disabled ? 3 : 1)) << 24 | TALL_CONTROL_BLUE), 0);
				}
			}
			else if (control == MENU_TABLE_CONTROL_PIP)
			{
				/* (before right words, after left ones) */
				short words = row->control_words[column_index];
				real at = !tall->columns[column_index].block->right ?
					(real)(offset.x + widget->horizontal_offset + words + TALL_CONTROL_PIP_GAP) :
					(real)(offset.x + widget->horizontal_offset + tall_width(tall, row->text[column_index]) - words -
						TALL_CONTROL_PIP_GAP - TALL_CONTROL_PIP_WIDTH);
				real top = (real)(offset.y + widget->vertical_offset) +
					(real)(row->control_line[column_index] - TALL_CONTROL_PIP_HEIGHT) * 0.5f;
				unsigned long alpha = disabled ? 0x55UL : 0xFFUL;

				menu_shape_rounded_box(at, top, at + TALL_CONTROL_PIP_WIDTH, top + TALL_CONTROL_PIP_HEIGHT,
					TALL_CONTROL_PIP_HEIGHT * 0.5f, 1.0f, row->control_value[column_index] > 0 ?
					(pixel32)(alpha << 24 | TALL_CONTROL_BLUE) : 0, (pixel32)(alpha << 24 | TALL_CONTROL_BLUE));
			}
		}
	}
}

/* a plate's value's arrows (style="plate") at its place's ends, a third
as strong at its limit, and again for a control not enabled: left and
right; the one the pointer would take (hover -1 or 1) lit, the other a
third as strong, as at a limit (user 2026-11-26 item 6); a list's down in the place of the right; a page's right alone,
white, at its place's left, where the other rows' left arrow sits (user
2026-11-24 item 7) */
static void tall_plate_arrows(struct screen_row_widgets const *row, short column_index, real x0, real x1, real middle,
	boolean disabled, short hover)
{
	short opens = row->control_opens[column_index], limit = row->control_limit[column_index];
	real half = TALL_PLATE_ARROW_HEIGHT * 0.5f, wide = TALL_PLATE_ARROW_WIDTH;
	unsigned long alpha = TALL_PLATE_ARROW_ALPHA / (disabled ? 3 : 1);
	boolean lit = row->row && row->row->animation.current_frame_index > 0;
	struct bitmap_data *side = menu_shape_bitmap(TALL_PLATE_ARROWS, (short)(lit ? 1 : 0));
	struct bitmap_data *dark = menu_shape_bitmap(TALL_PLATE_ARROWS, 0);
	struct bitmap_data *bright = menu_shape_bitmap(TALL_PLATE_ARROWS, 1);

	/* port: (a row opening a list pop-up: no arrows, a burger at its right,
	its three bars as tall as the arrows; M7 item 18) */
	if (opens == MENU_TABLE_OPENS_LIST)
	{
		real bar = TALL_PLATE_BURGER_BAR, gap = (TALL_PLATE_ARROW_HEIGHT - 3.0f * bar) * 0.5f;
		pixel32 color = (pixel32)((disabled ? 0x55UL : 0xFFUL) << 24 | 0xFFFFFFUL);
		long line;

		for (line = 0; line < 3; line++)
		{
			real top = middle - half + (real)line * (bar + gap);

			menu_shape_rounded_box(x1 - TALL_PLATE_BURGER_WIDTH, top, x1, top + bar, bar * 0.5f, 0.0f, color, 0);
		}
		return;
	}
	/* port: (a change waiting in the changes pop-up: no arrows, an
	anticlockwise open-loop arrow at its right, its head at its top pointing
	left; one vector path, menu_shape_revert; M7 item 4, user 2026-11-24
	items 1, 2) */
	if (opens == MENU_TABLE_OPENS_REVERT)
	{
		pixel32 color = (pixel32)((disabled ? 0x55UL : 0xFFUL) << 24 | 0xFFFFFFUL);
		real line = TALL_PLATE_REVERT_LINE, radius = half - 1.4f * line;

		menu_shape_revert(x1 - radius - 0.5f * line - 0.5f, middle, radius, line, color);
		return;
	}
	/* (the CE's arrows, their own strength, a third at a limit and again
	not enabled: drawn as pictures, the right one the left's turned over) */
	if (opens != MENU_TABLE_OPENS_PAGE && side)
	{
		unsigned long shown = disabled ? 0x55UL : 0xFFUL;

		menu_shape_rounded_picture(hover && bright && dark ? (hover < 0 ? bright : dark) : side, x0, middle - half,
			x0 + wide, middle + half, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
			(pixel32)((limit == -1 || hover > 0 ? shown / 3 : shown) << 24 | 0xFFFFFFUL));
		menu_shape_rounded_picture(hover && bright && dark ? (hover > 0 ? bright : dark) : side, x1 - wide,
			middle - half, x1, middle + half, 1.0f, 0.0f, 0.0f, 1.0f,
			0.0f, (pixel32)((limit == 1 || hover < 0 ? shown / 3 : shown) << 24 | 0xFFFFFFUL));
		return;
	}
	if (opens == MENU_TABLE_OPENS_PAGE)
	{
		menu_shape_triangle(x0 + wide, middle, x0, middle - half, x0, middle + half,
			(pixel32)((disabled ? 0x55UL : 0xFFUL) << 24 | TALL_CONTROL_WORDS >> 8));
		return;
	}
	menu_shape_triangle(x0, middle, x0 + wide, middle - half, x0 + wide, middle + half,
		(pixel32)((limit == -1 || hover > 0 ? alpha / 3 : alpha) << 24 | TALL_CONTROL_BLUE));
	menu_shape_triangle(x1, middle, x1 - wide, middle - half, x1 - wide, middle + half,
		(pixel32)((limit == 1 || hover < 0 ? alpha / 3 : alpha) << 24 | TALL_CONTROL_BLUE));
}

/* a row's plate (style="plate"), drawn as the row's widget is, under its
cells: rounded and filled, the focused or chosen one filled brighter and
ringed, a unit past it; a row with a change waiting barred at its left
(C15), a third as strong not enabled (C16); a heading's none. A table not
of plates (a touchscreen's), not of lanes, has its rows' bars alone */
/* a table of plates' panel, drawn as its widget is (under its lines): its
fill and ring, rounded; where the focused plate's tab meets it, open, the
tab's ring and fill run on across its edge (CE-E6702BA8's list-detail-panel
and list-selection-tab) */
/* port: the focused plate's tab and the panel it runs into drawn as one
path (GOAT H1's rule: one continuous outline for each shape, nothing
pieced; the join's seams, M7 item 2): the tab's left corners round
(TALL_PLATE_TAB_RADIUS), its top and foot curving into the panel's left
edge (TALL_PLATE_JOIN_RADIUS, 0: a square inner corner; into a corner's curve where they
meet the panel within its sweep, tangent to it), the panel's corners round
(TALL_PLATE_PANEL_RADIUS); in the display's pixels, so that each curve
meets the next exactly (draw FALSE: nothing drawn, only whether it would
be). FALSE, nothing drawn, where the tab is not within the panel's height */
static boolean tall_plate_union_draw(real tab_x0, real tab_y0, real tab_y1, real x0, real y0, real x1, real y1,
	boolean draw)
{
	real quarter = 1.57079633f;
	real rt = menu_shape_pixel_length(TALL_PLATE_TAB_RADIUS), rp = menu_shape_pixel_length(TALL_PLATE_PANEL_RADIUS);
	real f = menu_shape_pixel_length(TALL_PLATE_JOIN_RADIUS);
	real tx = menu_shape_pixel_at(tab_x0), ty0 = menu_shape_pixel_at(tab_y0), ty1 = menu_shape_pixel_at(tab_y1);
	real px0 = menu_shape_pixel_at(x0), py0 = menu_shape_pixel_at(y0);
	real px1 = menu_shape_pixel_at(x1), py1 = menu_shape_pixel_at(y1);
	real cx = px0 + rp, cy, fy;
	struct menu_shape_arc arcs[8];
	short count = 0;

	if (ty0 < py0 || ty1 > py1 || ty1 - ty0 < 2.0f * rt || tx + rt > px0 || px1 - px0 < 2.0f * rp ||
		py1 - py0 < 2.0f * rp)
	{
		return FALSE;
	}
	if (!draw)
		return TRUE;
#define TALL_ARC(cx_, cy_, r_, from_, to_) \
	(arcs[count].x = (cx_), arcs[count].y = (cy_), arcs[count].radius = (r_), arcs[count].from = (from_), \
		arcs[count].to = (to_), count++)
	TALL_ARC(tx + rt, ty0 + rt, rt, 2.0f * quarter, 3.0f * quarter);
	/* (the tab's top into the panel: along its side, or into its corner) */
	fy = ty0 - f;
	cy = py0 + rp;
	if (fy >= cy)
	{
		TALL_ARC(px0 - f, fy, f, quarter, 0.0f);
		TALL_ARC(cx, cy, rp, 2.0f * quarter, 3.0f * quarter);
	}
	else
	{
		real dy = fy - cy, fx = cx - (real)sqrt((double)MAX((rp + f) * (rp + f) - dy * dy, 0.0f));
		real at = (real)atan2((double)(cy - fy), (double)(cx - fx));

		TALL_ARC(fx, fy, f, quarter, at);
		TALL_ARC(cx, cy, rp, at + 2.0f * quarter, 3.0f * quarter);
	}
	TALL_ARC(px1 - rp, py0 + rp, rp, 3.0f * quarter, 4.0f * quarter);
	TALL_ARC(px1 - rp, py1 - rp, rp, 0.0f, quarter);
	/* (the panel's foot into the tab's) */
	fy = ty1 + f;
	cy = py1 - rp;
	if (fy <= cy)
	{
		TALL_ARC(cx, cy, rp, quarter, 2.0f * quarter);
		TALL_ARC(px0 - f, fy, f, 0.0f, -quarter);
	}
	else
	{
		real dy = fy - cy, fx = cx - (real)sqrt((double)MAX((rp + f) * (rp + f) - dy * dy, 0.0f));
		real at = (real)atan2((double)(cy - fy), (double)(cx - fx));

		TALL_ARC(cx, cy, rp, quarter, at + 2.0f * quarter);
		TALL_ARC(fx, fy, f, at, -quarter);
	}
	TALL_ARC(tx + rt, ty1 - rt, rt, quarter, 2.0f * quarter);
#undef TALL_ARC
	menu_shape_plasma_path(arcs, count, TALL_PLATE_EDGE, (pixel32)TALL_PLATE_FOCUSED, (pixel32)TALL_PLATE_RING);
	return TRUE;
}

static boolean tall_plate_join(struct screen_tall *tall, struct widget_instance const *widget, real x, real y,
	boolean draw);

static void tall_plate_panel_draw(struct screen_tall *tall, struct widget_instance const *widget, point2d offset)
{
	real x0 = (real)(offset.x + widget->horizontal_offset), y0 = (real)(offset.y + widget->vertical_offset);
	real x1 = x0 + (real)tall_width(tall, tall->panel_widget);
	real y1 = y0 + (real)tall_box_of(tall, tall->panel_widget)->height;

	/* (with the focused plate's tab, one path, where they meet: drawn here,
	under the panel's words and the rows' alike; tall_plate_join) */
	if (!tall_plate_join(tall, widget, x0, y0, TRUE))
	{
		menu_shape_plasma_box(x0, y0, x1, y1, TALL_PLATE_PANEL_RADIUS, TALL_PLATE_EDGE, (pixel32)TALL_PLATE_FOCUSED,
			(pixel32)TALL_PLATE_RING, 15);
	}
}

/* a table of plates' footer prompt's button frame (TALL_FRAME_HEIGHT): its
slot's width less a unit each side, in its middle; outlined while the
pointer is on it */
static void tall_pill_draw(struct screen_tall *tall, struct screen_prompt const *prompt, point2d offset)
{
	struct widget_instance *widget = prompt->widget;
	real x0 = (real)(offset.x + widget->horizontal_offset), y0 = (real)(offset.y + widget->vertical_offset);
	real x1, top, bottom;
	struct screen_box const *box = tall_box_of(tall, widget);
	real lift = ((real)TALL_PROMPT_HEIGHT - TALL_FRAME_HEIGHT) * 0.5f;

	x1 = x0 + (real)tall_width(tall, widget) - TALL_FRAME_SIDE;
	x0 += TALL_FRAME_SIDE;
	top = y0 + ((real)TALL_PROMPT_HEIGHT - TALL_FRAME_HEIGHT) * 0.5f;
	bottom = top + TALL_FRAME_HEIGHT;
	menu_shape_rounded_box(x0, top, x1, bottom, TALL_FRAME_RADIUS, 0.0f, (pixel32)TALL_FRAME_GLOW, 0);
	menu_shape_rounded_box(x0 + TALL_FRAME_INSET, top + TALL_FRAME_INSET, x1 - TALL_FRAME_INSET,
		bottom - TALL_FRAME_INSET, TALL_FRAME_RADIUS - TALL_FRAME_INSET, 1.0f, (pixel32)TALL_FRAME_FILL,
		(pixel32)TALL_FRAME_RING);
	/* (its rim only while the pointer is over it, not the keyboard's or a
	controller's focus; M7 item 1) */
	if (box && tall_pointer_over(tall, (real)box->at_x + TALL_FRAME_SIDE, (real)box->at_y + lift,
		(real)(box->at_x + tall_width(tall, widget)) - TALL_FRAME_SIDE, (real)box->at_y + lift + TALL_FRAME_HEIGHT))
	{
		menu_shape_rounded_box(x0 - 1.0f, top - 1.0f, x1 + 1.0f, bottom + 1.0f, TALL_FRAME_RADIUS + 1.0f, 1.0f, 0,
			(pixel32)TALL_FRAME_FOCUS_OUT);
		menu_shape_rounded_box(x0, top, x1, bottom, TALL_FRAME_RADIUS, 1.0f, 0, (pixel32)TALL_FRAME_FOCUS_EDGE);
		menu_shape_rounded_box(x0 + 1.0f, top + 1.0f, x1 - 1.0f, bottom - 1.0f, TALL_FRAME_RADIUS - 1.0f, 1.0f, 0,
			(pixel32)TALL_FRAME_FOCUS_IN);
	}
}

/* a table of plates' title's glow, behind its letters (TALL_TITLE_GLOW):
their box from the left the title's words are drawn at, as the widgets'
draw places a widget in its parent (ui_widget.c's
ui_widget_port_left_in_parent: its box's left, its offset, its anchor's
move to the screen's edge and its move in the wide layout), as wide as the
words it shows this frame at the title's scale (port: user 2026-11-26 item
4: from its box's left alone it stood right of the title by the anchor's
move, past 4:3) */
static void tall_title_glow(struct screen_tall *tall, struct widget_instance const *widget, point2d offset)
{
	unsigned short wide[MENU_SCREEN_MAXIMUM_TEXT];
	real x0 = (real)(offset.x + widget->horizontal_offset), y0 = (real)(offset.y + widget->vertical_offset);
	short width;

	tall_utf16(tall->title_text, wide, NUMBEROF(wide));
	width = pc_menu_text_width(tall->title, wide);
	if (width <= 0)
		return;
	x0 = (real)(offset.x + ui_widget_port_left_in_parent((struct widget_instance *)widget));
	menu_shape_glow(x0, y0 + TALL_TITLE_GLOW_TOP, x0 + (real)width * HEADER_TITLE_SCALE, y0 + TALL_TITLE_GLOW_FOOT,
		(pixel32)TALL_TITLE_GLOW, tall_title_glow_outset, tall_title_glow_alpha, TALL_TITLE_GLOW_STEPS);
}

/* port: whether the focused plate's tab is drawn with the panel as one path
(tall_plate_union_draw), and drawn so if draw: from either's place (widget,
the panel or a row, at x, y), the other's where its own draw puts it (the
rows scrolled by tall->shift, the panel not), so that whichever is drawn
first, both agree; while the tab is wholly inside the rows' window (one
scrolled part out is drawn cut, not joined) and its right meets the panel */
static boolean tall_plate_join(struct screen_tall *tall, struct widget_instance const *widget, real x, real y,
	boolean draw)
{
	struct screen_box *box = tall_box_of(tall, widget), *panel_box = tall_box_of(tall, tall->panel_widget);
	real base_x, base_y, cut[2], tab_x0, tab_y0, tab_x1, tab_y1, x0, y0;
	struct screen_box *row_box = NULL;
	short index;
	boolean was_cut, drawn;

	if (!tall->plates || !box || !panel_box || !tall->panel_widget->visible || tall->lanes >= 2)
		return FALSE;
	base_x = x - (real)box->at_x;
	base_y = y - (real)box->at_y + (widget == tall->panel_widget ? 0.0f : (real)tall->shift);
	for (index = 0; index < tall->row_count && !row_box; index++)
	{
		struct screen_row_widgets const *row = &tall->rows[index];

		if (row->row && row->row->visible && !row->plate_heading && row->row->animation.current_frame_index > 0)
			row_box = tall_box_of(tall, row->row);
	}
	if (!row_box)
		return FALSE;
	tab_x0 = base_x + (real)row_box->at_x - TALL_PLATE_EDGE;
	tab_x1 = base_x + (real)row_box->at_x + (real)tall_width(tall, row_box->widget);
	tab_y0 = base_y + (real)(row_box->at_y - tall->shift) - TALL_PLATE_EDGE;
	tab_y1 = tab_y0 + (real)tall->row_height + 2.0f * TALL_PLATE_EDGE;
	x0 = base_x + (real)panel_box->at_x;
	y0 = base_y + (real)panel_box->at_y;
	if (tab_x1 >= x0 + TALL_PLATE_EDGE)
		return FALSE;
	if (tall->scrolls && (tab_y0 < base_y + (real)(tall->rows_y - TALL_ROWS_CUT_OVER) ||
		tab_y1 > base_y + (real)(tall_rows_bottom(tall) + TALL_ROWS_CUT_OVER)))
	{
		return FALSE;
	}
	was_cut = menu_shape_cut_get(cut);
	menu_shape_cut_set(NULL);
	drawn = tall_plate_union_draw(tab_x0, tab_y0, tab_y1, x0, y0, x0 + (real)tall_width(tall, tall->panel_widget),
		y0 + (real)panel_box->height, draw);
	menu_shape_cut_set(was_cut ? cut : NULL);
	return drawn;
}

/* port: the band's detail's cue, under its words, while a click on it
opens something (user 2026-11-24 item 22): a chevron pointing down before
them, its words' colour; while the pointer is over them, the footer
buttons' frame (tall_pill_draw's, outlined) round chevron and words */
static void tall_detail_draw(struct screen_tall *tall, struct widget_instance const *widget, point2d offset)
{
	real words = tall_detail_words(tall);
	real right = (real)(offset.x + widget->horizontal_offset) + (real)tall_width(tall, tall->detail);
	real middle = (real)(offset.y + widget->vertical_offset) + TALL_DETAIL_HEIGHT * 0.5f;
	real chevron = right - words - TALL_DETAIL_CHEVRON_GAP - TALL_DETAIL_CHEVRON_WIDTH;
	real x0 = chevron - TALL_DETAIL_FRAME_PAD, x1 = right + TALL_DETAIL_FRAME_PAD;
	real top = middle - TALL_FRAME_HEIGHT * 0.5f, bottom = top + TALL_FRAME_HEIGHT;
	boolean over = tall_detail_over(tall);

	/* (the chevron while the pointer has the menus; else the View key's
	cap is the cue: tall_detail_key_frame) */
	if (words <= 0.0f || (tall->detail_key && tall->detail_key->visible))
		return;
	if (over)
	{
		menu_shape_rounded_box(x0, top, x1, bottom, TALL_FRAME_RADIUS, 0.0f, (pixel32)TALL_FRAME_GLOW, 0);
		menu_shape_rounded_box(x0 + TALL_FRAME_INSET, top + TALL_FRAME_INSET, x1 - TALL_FRAME_INSET,
			bottom - TALL_FRAME_INSET, TALL_FRAME_RADIUS - TALL_FRAME_INSET, 1.0f, (pixel32)TALL_FRAME_FILL,
			(pixel32)TALL_FRAME_RING);
		menu_shape_rounded_box(x0 - 1.0f, top - 1.0f, x1 + 1.0f, bottom + 1.0f, TALL_FRAME_RADIUS + 1.0f, 1.0f, 0,
			(pixel32)TALL_FRAME_FOCUS_OUT);
		menu_shape_rounded_box(x0, top, x1, bottom, TALL_FRAME_RADIUS, 1.0f, 0, (pixel32)TALL_FRAME_FOCUS_EDGE);
		menu_shape_rounded_box(x0 + 1.0f, top + 1.0f, x1 - 1.0f, bottom - 1.0f, TALL_FRAME_RADIUS - 1.0f, 1.0f, 0,
			(pixel32)TALL_FRAME_FOCUS_IN);
	}
	menu_shape_triangle(chevron, middle - TALL_DETAIL_CHEVRON_HEIGHT * 0.5f,
		chevron + TALL_DETAIL_CHEVRON_WIDTH, middle - TALL_DETAIL_CHEVRON_HEIGHT * 0.5f,
		chevron + TALL_DETAIL_CHEVRON_WIDTH * 0.5f, middle + TALL_DETAIL_CHEVRON_HEIGHT * 0.5f,
		(pixel32)(over ? 0xFFFFFFFFUL : TALL_DETAIL_BLUE));
}

static void tall_plate_draw(struct screen_tall *tall, struct widget_instance const *widget, point2d offset)
{
	short row_index;

	if (tall->plates && tall->detail && widget == tall->detail && widget->visible)
	{
		tall_detail_draw(tall, widget, offset);
		return;
	}
	if (tall->plates && tall->title && widget == tall->title && widget->visible)
	{
		tall_title_glow(tall, widget, offset);
		return;
	}
	if (tall->plates && widget->visible && halo_keyboard_prompts() && !ui_widget_port_touch_menus())
	{
		for (row_index = 0; row_index < tall->prompt_count; row_index++)
		{
			if (tall->prompts[row_index].widget == widget)
			{
				tall_pill_draw(tall, &tall->prompts[row_index], offset);
				return;
			}
		}
	}
	if (tall->plates && widget == tall->panel_widget && widget->visible)
	{
		tall_plate_panel_draw(tall, widget, offset);
		return;
	}
	for (row_index = 0; tall->lanes < 2 && row_index < tall->row_count; row_index++)
	{
		struct screen_row_widgets const *row = &tall->rows[row_index];
		real x0, y0, x1, y1;

		if (row->row != widget || !widget->visible || row->plate_heading || (!tall->plates && !row->plate_edited))
			continue;
		x0 = (real)(offset.x + widget->horizontal_offset);
		y0 = (real)(offset.y + widget->vertical_offset);
		x1 = x0 + (real)tall_width(tall, row->row);
		y1 = y0 + (real)tall->row_height;
		if (!tall->plates)
			;
		else if (widget->animation.current_frame_index > 0 && tall->panel_widget &&
			tall_plate_join(tall, widget, x0, y0, FALSE))
			/* (its tab and the panel it runs into, one path: the panel's draw) */
			;
		else if (widget->animation.current_frame_index > 0 && tall->listing)
		{
			/* (a list pop-up's: its selection tab plain, no plasma; M7 item
			17) */
			menu_shape_rounded_box(x0 - TALL_PLATE_EDGE, y0 - TALL_PLATE_EDGE, x1 + TALL_PLATE_EDGE,
				y1 + TALL_PLATE_EDGE, TALL_PLATE_TAB_RADIUS, TALL_PLATE_EDGE, (pixel32)TALL_PLATE_FOCUSED,
				(pixel32)TALL_PLATE_RING);
		}
		else if (widget->animation.current_frame_index > 0)
			menu_shape_plasma_box(x0 - TALL_PLATE_EDGE, y0 - TALL_PLATE_EDGE, x1 + TALL_PLATE_EDGE,
				y1 + TALL_PLATE_EDGE, TALL_PLATE_TAB_RADIUS, TALL_PLATE_EDGE, (pixel32)TALL_PLATE_FOCUSED,
				(pixel32)TALL_PLATE_RING, 15);
		/* (an unfocused row: its words alone, no plate behind them, as CE's
		lists; M6 item 4) */
		if (row->plate_edited)
			menu_shape_rounded_box(x0 + TALL_PLATE_BAR_X, y0 + TALL_PLATE_BAR_INSET, x0 + TALL_PLATE_BAR_X + 2.0f,
				y1 - TALL_PLATE_BAR_INSET, 1.0f, 0.0f, (pixel32)((row->plate_disabled ? 0x55UL : 0xFFUL) << 24 |
				TALL_CONTROL_BLUE), 0);
		/* port: (its pin mark: filled pinned; hollow on the row focused,
		which a click on it, R3 or / pins; item 17) */
		if (tall->plates && (row->plate_pin == 2 || (row->plate_pin == 1 && widget->animation.current_frame_index > 0)))
		{
			real radius = TALL_PLATE_PIN_RADIUS;
			pixel32 ink = (pixel32)((row->plate_disabled ? 0x55UL : 0xFFUL) << 24 | 0xFFFFFFUL);

			menu_shape_pin(x0 + tall_pin_left(row) + radius, 0.5f * (y0 + y1) - 0.5f * radius, radius, 1.0f,
				row->plate_pin == 2 ? ink : 0, row->plate_pin == 2 ? 0 : (pixel32)TALL_PLATE_PIN_HOLLOW);
		}
	}
}

/* tabs drawn as folders (style="folder"): as the strip is drawn, under its
tabs, a line across it, open under the current tab, whose outline rises
from it, its top corners rounded, filled (the brighter while the tabs have
the focus); as a marked tab is, a dot after its words; as the keys that
step them are, an arrow each */
static void tall_tabs_draw(struct screen_tall *tall, struct widget_instance const *widget, point2d offset)
{
	real middle = (real)TALL_TAB_HEIGHT * 0.5f;
	short index;

	if (!tall->folders || !tall->strip || !widget->visible)
		return;
	if (widget == tall->strip)
	{
		real sx = (real)(offset.x + widget->horizontal_offset), sy = (real)(offset.y + widget->vertical_offset);
		real left = 0.0f, right = 0.0f, foot = 0.0f, from = 0.0f, to = 0.0f, shift = 0.0f;
		boolean any = FALSE, current = FALSE;
		pixel32 line = (pixel32)TALL_PLATE_RING;
		short window_from, window_to;
		boolean across = FALSE;
		real across_cut[2], across_fade[2] = { 0.0f, 0.0f };

		for (index = 0; index < tall->tab_count; index++)
		{
			struct widget_instance const *tab = tall->tab_widgets[index];
			struct screen_box const *box = tall_box_of(tall, tall->tab_widgets[index]);
			real x0 = sx + (real)tab->horizontal_offset, x1 = x0 + (real)tall->tab_span[index];

			if (!tab->visible)
				continue;
			if (box)
				shift = x0 - (real)box->at_x;
			left = any ? MIN(left, x0) : x0;
			right = any ? MAX(right, x1) : x1;
			foot = sy + (real)tab->vertical_offset + (real)(TALL_TAB_HEIGHT + TALL_FOLDER_HEIGHT) * 0.5f;
			any = TRUE;
			if (index == tall->tab_shown)
			{
				from = x0;
				to = x1;
				current = TRUE;
			}
		}
		if (!any)
			return;
		/* (M6 item 10: gliding, the line and the current folder stay
		between the keys, where the tabs are cut; the folder as wide as its
		tab, cut there, not narrowed to it: user 2026-11-24 item 8) */
		if (tall_tabs_window(tall, &window_from, &window_to))
		{
			left = MAX(left, shift + (real)window_from + 2.0f);
			right = MIN(right, shift + (real)window_to - 4.0f);
			current = current && MIN(to, right) > MAX(from, left);
			across_cut[0] = left;
			across_cut[1] = right;
			across = TRUE;
			/* (faded in from a side it glides part past, as its words are:
			user 2026-11-24) */
			across_fade[0] = from < left ? (real)TALL_ROWS_FADE : 0.0f;
			across_fade[1] = to > right ? (real)TALL_ROWS_FADE : 0.0f;
		}
		left -= TALL_FOLDER_REACH;
		right += TALL_FOLDER_REACH;
		if (current)
		{
			/* (M6 item 3: no fill under its words but while the tabs have
			the focus; open at its foot: drawn past it, its foot's line and
			corners cut off) */
			pixel32 fill = (pixel32)(tall->body->focused_child == tall->strip ? TALL_FOLDER_FOCUSED : 0);
			real cut[2], before[2];
			boolean was_cut = menu_shape_cut_get(before);

			cut[0] = was_cut ? before[0] : foot - (real)TALL_FOLDER_HEIGHT - 4.0f;
			cut[1] = was_cut ? MIN(before[1], foot) : foot;
			menu_shape_cut_set(cut);
			menu_shape_cut_across_set(across ? across_cut : NULL);
			menu_shape_cut_across_fade_set(across ? across_fade : NULL);
			menu_shape_rounded_box(from, foot - (real)TALL_FOLDER_HEIGHT, to,
				foot + TALL_FOLDER_RADIUS + TALL_FOLDER_LINE, TALL_FOLDER_RADIUS, TALL_FOLDER_LINE, fill, line);
			menu_shape_cut_across_fade_set(NULL);
			menu_shape_cut_across_set(NULL);
			menu_shape_cut_set(was_cut ? before : NULL);
			if (from + TALL_FOLDER_LINE > left)
				menu_shape_rounded_box(left, foot - TALL_FOLDER_LINE, from + TALL_FOLDER_LINE, foot, 0.0f, 0.0f, line, 0);
			if (right > to - TALL_FOLDER_LINE)
				menu_shape_rounded_box(to - TALL_FOLDER_LINE, foot - TALL_FOLDER_LINE, right, foot, 0.0f, 0.0f, line, 0);
		}
		else
			menu_shape_rounded_box(left, foot - TALL_FOLDER_LINE, right, foot, 0.0f, 0.0f, line, 0);
		return;
	}
	for (index = 0; index < tall->tab_count; index++)
	{
		real x, y;
		struct screen_box const *box;
		short window_from, window_to;

		if (tall->tab_widgets[index] != widget || !tall->tab_marked[index])
			continue;
		x = (real)(offset.x + widget->horizontal_offset) + (real)(TALL_FOLDER_PAD + tall->tab_words[index]) +
			TALL_FOLDER_DOT_GAP;
		y = (real)(offset.y + widget->vertical_offset) + middle;
		/* (gliding: a dot past the keys not drawn, as its tab's words are cut
		there) */
		if ((box = tall_box_of(tall, tall->tab_widgets[index])) != NULL && tall_tabs_window(tall, &window_from, &window_to))
		{
			real shift = (real)(offset.x + widget->horizontal_offset) - (real)box->at_x;

			if (x < shift + (real)window_from || x + 2.0f * TALL_FOLDER_DOT > shift + (real)window_to)
				continue;
		}
		menu_shape_rounded_box(x, y - TALL_FOLDER_DOT, x + 2.0f * TALL_FOLDER_DOT, y + TALL_FOLDER_DOT, TALL_FOLDER_DOT,
			0.0f, (pixel32)(0xFFUL << 24 | TALL_CONTROL_BLUE), 0);
	}
	/* (M7 item 7: the keys' arrows the CE's arrow_sm, as a plate's, at their
	own strength (the tabs wrap: there is always one before and after), lit
	while the pointer is over the key; as far in from the room's ends at
	both sides) */
	for (index = 0; index < 2; index++)
	{
		real x = (real)(offset.x + widget->horizontal_offset) + (index ? 14.0f : 10.0f);
		real y = (real)(offset.y + widget->vertical_offset) + middle, half = TALL_PLATE_ARROW_HEIGHT * 0.5f;
		struct screen_box const *box = tall_box_of(tall, widget);
		boolean over = box && tall_pointer_over(tall, (real)box->at_x, (real)box->at_y,
			(real)(box->at_x + tall_width(tall, tall->tab_keys[index])), (real)(box->at_y + TALL_TAB_HEIGHT));
		struct bitmap_data *side = menu_shape_bitmap(TALL_PLATE_ARROWS, (short)(over ? 1 : 0));

		if (tall->tab_keys[index] != widget || !side)
			continue;
		menu_shape_rounded_picture(side, x, y - half, x + TALL_PLATE_ARROW_WIDTH, y + half, index ? 1.0f : 0.0f, 0.0f,
			index ? 0.0f : 1.0f, 1.0f, 0.0f, 0xFFFFFFFFUL);
	}
}

static void tall_chat_keyboard_draw(struct screen_tall *tall, point2d offset)
{
	int keyboard = FALSE;
	short screen_width = (short)halo_screen_width();
	short ui_offset = (short)((screen_width - SCREEN_WIDTH) / 2);
	struct screen_box const *panel = tall->panel_widget ? tall_box_of(tall, tall->panel_widget) : NULL;
	short x0, x1, y1, y0;

	if (!tall->chat_source || !tall->chat_source->keyboard || !tall->chat_source->typed(&keyboard) || !keyboard)
		return;
	if (ui_widget_port_touch_menus() || !panel)
	{
		x0 = (short)(SCREEN_WIDTH / 2 - 260);
		x1 = (short)(SCREEN_WIDTH / 2 + 260);
		y1 = (short)(SCREEN_HEIGHT - 8);
	}
	else
	{
		x0 = panel->at_x;
		x1 = (short)(panel->at_x + tall_width(tall, tall->panel_widget));
		y1 = (short)(TALL_PANEL_Y + TALL_PANEL_HEIGHT - tall->lift - 4);
	}
	y0 = (short)(y1 - 5 * TALL_CHAT_KEYBOARD_ROW);
	{
		short font_width;
		long font = tall->chat_input ? ui_widget_port_text_box_font(tall->chat_input, &font_width) : NONE;

		tall->chat_source->keyboard(font, (short)(offset.x + x0), (short)(offset.y + y0), (short)(offset.x + x1),
			(short)(offset.y + y1), screen_width, (short)SCREEN_HEIGHT);
	}
	(void)ui_offset;
}

/* the column titles passed over by the d-pad and the stick with a
controller's prompts (the pointer's alone then: X sorts, R3 searches, and
their row lit nothing, so a press of A there sorted the list in place of
joining the game the row and the panel showed): the focus moved onto them
goes on the way it came, down from the tabs to the first row (or the next
block below), up from the rows to the tabs (or the next block above). With
the keyboard's prompts they stay a stop of the arrows, as they were (Enter
sorts); the pointer still focuses and clicks them */
static void tall_titles_passed(struct screen_tall *tall)
{
	struct widget_instance *focused = tall->body->focused_child;
	struct widget_instance *each, *tail;
	boolean down = FALSE;

	if (focused && focused == tall->titles && focused != tall->focus_last && !ui_widget_port_pointer_focused() &&
		!halo_keyboard_prompts() && !tall_search_editing(tall))
	{
		/* (down: it came from a block before the titles in the body) */
		for (each = tall->titles->previous; each; each = each->previous)
			down |= each == tall->focus_last;
		for (tail = tall->body->child; tail && tail->next; tail = tail->next)
			;
		each = down ? tall->titles->next : tall->titles->previous;
		while (each != tall->titles)
		{
			if (!each)
				each = down ? tall->body->child : tail;
			else if (each->visible && !each->disabled)
				break;
			else
				each = down ? each->next : each->previous;
		}
		if (each && each != tall->titles)
			tall_focus(tall->body, each);
	}
	tall->focus_last = tall->body->focused_child;
}

/* ---------- events */

/* a target's action run: a row's (the table's do, or a cell's of a column
with its own do, clicked), a title's (its sort), a tab's, a button's; a
search's part begun, ended or cleared */
static boolean tall_do(struct screen_open *open, struct widget_instance *widget, struct event_record *event,
	boolean *deleted)
{
	struct screen_tall *tall = tall_of(open);
	long index;

	*deleted = FALSE;
	for (index = 0; tall && index < tall->target_count; index++)
	{
		struct screen_target const *target = &tall->targets[index];
		boolean result;

		if (target->widget != widget)
			continue;
		switch (target->kind)
		{
		case _target_search_icon:
		case _target_search_field:
			/* (typed into, or if it is, left with its words; a touchscreen's
			typed into again, its keyboard back) */
			if (target->kind == _target_search_field && tall_search_editing(tall) &&
				tall->search_editing == target->index && !ui_widget_port_touch_menus())
			{
				tall_search_end(tall);
				return TRUE;
			}
			tall_search_begin(tall, target->index);
			return TRUE;
		case _target_search_clear:
			tall_search_clear(tall, target->index);
			ui_play_audio_feedback_sound(TALL_SOUND_BACK);
			return TRUE;
		case _target_row:
		{
			long column_index;
			short x = 0, y = 0;
			/* (its click read once, for each place along the row below:
			feedback 2026-11-24-b, the pin's check took it before) */
			boolean clicked = screen_take_click(&x, &y);

			/* port: (a click or a tap on a heading's words where it is the
			way back: gone back, as B, not the row chosen's A) */
			if (clicked && tall->source && tall->source->heading_click)
			{
				short slot;

				for (slot = 0; slot < tall->row_count; slot++)
				{
					if (tall_heading_back_at(tall, &tall->rows[slot], (real)x, (real)y))
						return tall->source->heading_click((short)(tall->view.first + slot), 1) != 0;
				}
			}
			/* port: (a click on its pin mark: the table's pin, item 17) */
			if (tall->table && tall->table->pin_action && tall->plates && tall->rows[target->index].plate_pin &&
				clicked)
			{
				struct screen_box const *box = tall_box_of(tall, tall->rows[target->index].row);
				real left = box ? (real)box->at_x + tall_pin_left(&tall->rows[target->index]) : 0.0f;

				if (box && (real)x >= left - 3.0f && (real)x < left + 2.0f * TALL_PLATE_PIN_RADIUS + 4.0f)
				{
					screen_action_row = target->index;
					result = screen_action_run(widget, event, tall->table->pin_action, deleted);
					screen_action_row = NONE;
					return result;
				}
			}
			/* (a click on a cell of a column of its own do: that) */
			for (column_index = 0; column_index < tall->column_count; column_index++)
			{
				struct widget_instance *cell = tall->rows[target->index].picture[column_index];

				if (!tall->columns[column_index].block->action || !cell || !cell->visible)
					continue;
				if (clicked)
				{
					short left = tall_box_of(tall, cell)->at_x;

					if (x >= left - 4 && x < left + 20)
					{
						screen_action_row = target->index;
						result = screen_action_run(widget, event, tall->columns[column_index].block->action, deleted);
						screen_action_row = NONE;
						return result;
					}
				}
				break;
			}
			/* port: (a click on its value's left or right arrow: its table's
			left or right, as the keys, stopping at its ends; A, or a click on
			the value, steps on: feedback 2026-11-24-b, a left arrow's click
			stepped right) */
			if (clicked && tall->table)
			{
				short side = tall_control_arrow(&tall->rows[target->index], x);
				char const *step = side < 0 ? tall->table->left_action : side > 0 ? tall->table->right_action : NULL;

				if (step)
				{
					screen_action_row = target->index;
					result = screen_action_run(widget, event, step, deleted);
					screen_action_row = NONE;
					return result;
				}
			}
			if (!target->action)
				return FALSE;
			/* (a click or a tap on a control cell's segments or bar: where
			along them, for the action) */
			{
				struct screen_row_widgets const *row = &tall->rows[target->index];

				for (column_index = 0; column_index < tall->column_count; column_index++)
				{
					if (row->control[column_index] == MENU_TABLE_CONTROL_SEGMENTS ||
						row->control[column_index] == MENU_TABLE_CONTROL_BAR)
					{
						if (clicked)
							menu_table_control_pick = tall_control_at(row, x);
						/* port: (a second click on a slider's bar of a table
						scrolling by the pixel, soon and close by: its number
						typed, M5) */
						if (tall->scrolls && menu_table_control_pick != NONE &&
							row->control[column_index] == MENU_TABLE_CONTROL_BAR &&
							clicked && menu_slider_press(&tall->slider_clicks, (float)x, (float)y, 0.0f, 1.0f,
								(long)ui_widget_port_milliseconds()) == MENU_SLIDER_DOUBLE)
						{
							menu_table_control_pick = MENU_TABLE_CONTROL_TYPED;
						}
						break;
					}
				}
			}
			if (tall->plates)
				tall_anchor(tall, target->index);
			screen_action_row = target->index;
			result = screen_action_run(widget, event, target->action, deleted);
			screen_action_row = NONE;
			menu_table_control_pick = NONE;
			return result;
		}
		case _target_chat:
			return target->action && screen_action_run(widget, event, target->action, deleted);
		case _target_choice:
		{
			/* (A, or a click or a tap on its right half: its right; on its
			left half, its left) */
			struct screen_line const *line = &tall->lines[target->index];
			short x, y;
			char const *action = line->block->right_action;

			if (line->widget->disabled)
				return FALSE;
			if (screen_take_click(&x, &y))
			{
				struct screen_box const *box = tall_box_of(tall, line->widget);

				if (box && x < box->at_x + tall_width(tall, line->widget) / 2 + PANEL_CHOICE_VALUE_X / 2)
					action = line->block->left_action;
			}
			result = screen_action_run(widget, event, action, deleted);
			if (result && !*deleted)
				ui_play_audio_feedback_sound(TALL_SOUND_FORWARD);
			return result;
		}
		default:
			return target->action && screen_action_run(widget, event, target->action, deleted);
		}
	}
	return FALSE;
}

/* left or right (step -1 or 1) on a widget of the screen: a choice's left
or right, a row's its table's (its row given), FALSE for what it leaves */
static boolean tall_step(struct screen_open *open, struct widget_instance *widget, struct event_record *event,
	boolean *deleted, short step)
{
	struct screen_tall *tall = tall_of(open);
	long index;

	*deleted = FALSE;
	for (index = 0; tall && index < tall->target_count; index++)
	{
		struct screen_target const *target = &tall->targets[index];
		char const *action = NULL;
		boolean result;

		if (target->widget != widget)
			continue;
		if (target->kind == _target_choice)
		{
			struct screen_line const *line = &tall->lines[target->index];

			if (line->widget->disabled)
				return FALSE;
			action = step < 0 ? line->block->left_action : line->block->right_action;
		}
		else if (target->kind == _target_row)
			action = step < 0 ? tall->table->left_action : tall->table->right_action;
		if (!action)
			return FALSE;
		screen_action_row = target->kind == _target_row ? target->index : NONE;
		result = screen_action_run(widget, event, action, deleted);
		screen_action_row = NONE;
		if (result && !*deleted && target->kind == _target_choice)
			ui_play_audio_feedback_sound(TALL_SOUND_FORWARD);
		return result;
	}
	return FALSE;
}

/* a key pressed on the screen: a button's of its own do (the bar's, the
band's, a panel's or a table's: the key whose button is shown), LB and RB
the tabs either side (their do), B while a search is typed into its words
cleared; FALSE for what the screen leaves to its widgets */
static boolean tall_key(struct screen_open *open, struct widget_instance *screen, struct event_record *event,
	boolean *deleted)
{
	struct screen_tall *tall = tall_of(open);
	short button;
	long index;

	*deleted = FALSE;
	if (!tall || event->type != SCREEN_EVENT_BUTTON || event->data.button.value != 1)
		return FALSE;
	button = event->data.button.index;
	if (tall_search_editing(tall) && (button == _gamepad_analog_button_b || button == _gamepad_binary_button_back))
	{
		tall_search_clear(tall, tall->search_editing);
		ui_play_audio_feedback_sound(TALL_SOUND_BACK);
		return TRUE;
	}
	if (tall->strip && tall->strip->visible && tall->tab_count &&
		(button == _gamepad_analog_button_white || button == _gamepad_analog_button_black))
	{
		short step = button == _gamepad_analog_button_black ? 1 : -1;
		short at = (short)(tall->tab_shown == NONE ? 0 : tall->tab_shown), tries;

		/* (past a hidden tab, tab_hidden) */
		for (tries = 0; tries < tall->tab_count; tries++)
		{
			at = (short)((at + step + tall->tab_count) % tall->tab_count);
			if (!tall->tab_hidden[at])
				break;
		}
		return screen_action_run(screen, event, tall->tab_blocks[at]->action, deleted);
	}
	{
		struct screen_prompt *prompts[TALL_MAXIMUM_PROMPTS + TALL_MAXIMUM_PANELS * TALL_MAXIMUM_PANEL_BUTTONS + 2];
		long count = 0, made;

		for (index = 0; index < tall->prompt_count; index++)
			prompts[count++] = &tall->prompts[index];
		prompts[count++] = &tall->header_button;
		for (index = 0; index < tall->panel_count; index++)
		{
			for (made = 0; made < tall->panels[index].button_count; made++)
				prompts[count++] = &tall->panels[index].buttons[made];
		}
		prompts[count++] = &tall->table_button;
		for (index = 0; index < count; index++)
		{
			struct screen_prompt *prompt = prompts[index];

			if (!prompt->widget || !prompt->block || !prompt->block->action ||
				!(prompt->widget->visible || (prompt->block->key_only && tall_shown(tall, prompt->block))) ||
				(prompt->widget->parent && !prompt->widget->parent->visible) ||
				tall_key_button(prompt->key) != button || !strcmp(prompt->key, "accept"))
			{
				continue;
			}
			return screen_action_run(screen, event, prompt->block->action, deleted);
		}
	}
	return FALSE;
}

/* a prompt of the bar chosen (A, a click or a tap on it): its do, else its
key pressed */
static boolean tall_prompt(struct screen_open *open, struct widget_instance *widget, struct event_record *event,
	boolean *deleted, short controller)
{
	struct screen_tall *tall = tall_of(open);
	long index;

	*deleted = FALSE;
	for (index = 0; tall && index < tall->prompt_count; index++)
	{
		struct screen_prompt *prompt = &tall->prompts[index];

		if (prompt->widget != widget)
			continue;
		if (prompt->block->action)
			return screen_action_run(widget, event, prompt->block->action, deleted);
		if (!strcmp(prompt->key, "accept"))
		{
			struct widget_instance *focused = tall->body->focused_child;

			return focused && focused != tall->bar && tall_do(open, focused, event, deleted);
		}
		event_manager_post_button(controller, tall_key_button(prompt->key));
		return TRUE;
	}
	return FALSE;
}

/* "search next" (the next of the screen's searches typed into, from the
first) and "search clear" (every one's words cleared, the focus on the
first row) */
static boolean screen_call_search(struct widget_instance *widget, struct event_record *event, char const *name,
	boolean *deleted)
{
	struct screen_open *open = screen_open_of(widget_instance_get_topmost_parent(widget));
	struct screen_tall *tall = open ? tall_of(open) : NULL;
	short index;

	(void)event;
	*deleted = FALSE;
	if (!tall || !tall->search_count)
		return FALSE;
	if (!strcmp(name, "search next"))
	{
		short next = tall_search_editing(tall) ? (short)((tall->search_editing + 1) % tall->search_count) : 0;

		tall_search_begin(tall, next);
		return TRUE;
	}
	for (index = 0; index < tall->search_count; index++)
		tall_search_clear(tall, index);
	ui_play_audio_feedback_sound(TALL_SOUND_BACK);
	return TRUE;
}

/* a panel's Spartan's original picture and a panel's <picture>: drawn
whole, shrunk or grown to their boxes (menu_screen_picture_stretched) */
static boolean tall_stretched(struct widget_instance const *widget)
{
	long open_index, index;

	for (open_index = 0; open_index < SCREEN_MAXIMUM_OPEN; open_index++)
	{
		struct screen_tall *tall = tall_screens[open_index];

		for (index = 0; tall && screens.open[open_index].widget && index < tall->line_count; index++)
		{
			if (tall->lines[index].widget == widget && (tall->lines[index].block->kind == MENU_SCREEN_SPARTAN ||
				tall->lines[index].block->kind == MENU_SCREEN_PICTURE))
			{
				return TRUE;
			}
		}
	}
	return FALSE;
}

/* the hooks' boxes: a block's width and picture where its screen says */
static boolean tall_picture_of(struct widget_instance const *widget, long *bitmap_tag, rectangle2d *bounds)
{
	long open_index;

	for (open_index = 0; open_index < SCREEN_MAXIMUM_OPEN; open_index++)
	{
		struct screen_tall *tall = tall_screens[open_index];
		struct screen_box const *box;

		if (!tall || !screens.open[open_index].widget)
			continue;
		box = tall_box_of(tall, widget);
		if (!box)
			continue;
		*bitmap_tag = box->picture;
		if (box->width)
			bounds->x1 = (short)(bounds->x0 + box->width);
		bounds->x1 = (short)(bounds->x1 + tall_wide(box->dw, TRUE, box->centred) + box->reach);
		if (box->height)
			bounds->y1 = (short)(bounds->y0 + box->height);
		return box->width || box->height || box->dw || box->picture != NONE;
	}
	return FALSE;
}

static boolean tall_color_of(struct widget_instance const *widget, real_argb_color *color)
{
	long open_index;

	for (open_index = 0; open_index < SCREEN_MAXIMUM_OPEN; open_index++)
	{
		struct screen_tall *tall = tall_screens[open_index];
		struct screen_box const *box;

		if (!tall || !screens.open[open_index].widget)
			continue;
		box = tall_box_of(tall, widget);
		if (!box || !box->color)
			continue;
		color->red = (real)((box->color >> 24) & 0xFF) / 255.0f;
		color->green = (real)((box->color >> 16) & 0xFF) / 255.0f;
		color->blue = (real)((box->color >> 8) & 0xFF) / 255.0f;
		return TRUE;
	}
	return FALSE;
}
