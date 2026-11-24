/*
GOAT_MENU_GEOMETRY.INC
GOAT H1's Settings: pure layout rules of its tall screen (M7), apart from the
widgets so that the harness can test them (tools/harness/tests/
goat_menu_geometry.c): a slider's fill's right corner, and a folder tab's width.
*/

/* where in a slider's range its fill's right end starts to round (M7 item
13: square up to here, round at the range's end) */
#define GOAT_SLIDER_ROUND_FROM 0.95f

/* a slider's fill's right corners' radius at value, in a range least to most
(any range, either way round: a Field of View's as a volume's): none up to
GOAT_SLIDER_ROUND_FROM of the way along, radius at its end, eased between
(smoothstep, so that the corner starts and ends its change gently); none for
an empty range */
static float goat_slider_corner(float value, float least, float most, float radius)
{
	float along;

	if (most == least || !(radius > 0.0f))
		return 0.0f;
	along = (value - least) / (most - least);
	if (!(along > GOAT_SLIDER_ROUND_FROM))
		return 0.0f;
	if (along >= 1.0f)
		return radius;
	along = (along - GOAT_SLIDER_ROUND_FROM) / (1.0f - GOAT_SLIDER_ROUND_FROM);
	return radius * along * along * (3.0f - 2.0f * along);
}

/* a folder tab's width (M7 item 5): its title's words, room either side of
them, and the changed-setting dot's room after them while it is marked */
static short goat_tab_width(short words, int marked, short pad, short dot)
{
	if (words < 0)
		words = 0;
	return (short)(words + 2 * pad + (marked ? dot : 0));
}
