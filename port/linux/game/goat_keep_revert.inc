/*
GOAT_KEEP_REVERT.INC

A display-change keep-or-revert countdown.  It is deliberately independent
of the menu and display code so callers can apply the chosen mode themselves.
*/

/* the normal display-change decision period, in milliseconds */
#define GOAT_KEEP_REVERT_DEFAULT_MS 20000L
/* time after a mode appears during which ordinary input is ignored */
#define GOAT_KEEP_REVERT_GUARD_MS 500L
/* time added by one EXTEND input, in milliseconds */
#define GOAT_KEEP_REVERT_EXTEND_MS 20000L

enum goat_keep_revert_state
{
	GOAT_KEEP_REVERT_WAITING,
	GOAT_KEEP_REVERT_COUNTING,
	GOAT_KEEP_REVERT_KEPT,
	GOAT_KEEP_REVERT_REVERTED
};

enum goat_keep_revert_input
{
	GOAT_KEEP_REVERT_KEEP,
	GOAT_KEEP_REVERT_REVERT,
	GOAT_KEEP_REVERT_BACK,
	GOAT_KEEP_REVERT_EXTEND,
	GOAT_KEEP_REVERT_OTHER,
	GOAT_KEEP_REVERT_DISPLAY_LOST
};

struct goat_keep_revert
{
	enum goat_keep_revert_state state;
	long timer_ms;
	long landed_at;
	long deadline;
	long period_ms;
	long extensions;
};

/* whether milliseconds is one of Settings' offered countdown choices */
static int goat_keep_revert_timer_valid(long milliseconds)
{
	return milliseconds == 0L || milliseconds == 15000L || milliseconds == 20000L ||
		milliseconds == 40000L || milliseconds == 60000L || milliseconds == 200000L;
}

/* start a pending display change; landing, rather than this, starts its clock */
static void goat_keep_revert_begin(struct goat_keep_revert *keep_revert, long timer_ms)
{
	keep_revert->state = GOAT_KEEP_REVERT_WAITING;
	keep_revert->timer_ms = timer_ms;
	keep_revert->landed_at = 0L;
	keep_revert->deadline = 0L;
	keep_revert->period_ms = 0L;
	keep_revert->extensions = 0L;
}

/* mark the changed mode visible and begin the input guard and countdown */
static void goat_keep_revert_landed(struct goat_keep_revert *keep_revert, long now)
{
	if (keep_revert->state != GOAT_KEEP_REVERT_WAITING)
		return;
	keep_revert->state = GOAT_KEEP_REVERT_COUNTING;
	keep_revert->landed_at = now;
	keep_revert->deadline = now + keep_revert->timer_ms;
	keep_revert->period_ms = keep_revert->timer_ms;
}

/* take one choice, returning the resulting state */
static enum goat_keep_revert_state goat_keep_revert_input(struct goat_keep_revert *keep_revert, long now,
	enum goat_keep_revert_input input)
{
	if (keep_revert->state == GOAT_KEEP_REVERT_KEPT || keep_revert->state == GOAT_KEEP_REVERT_REVERTED)
		return keep_revert->state;
	if (input == GOAT_KEEP_REVERT_DISPLAY_LOST)
	{
		keep_revert->state = GOAT_KEEP_REVERT_REVERTED;
		return keep_revert->state;
	}
	if (keep_revert->state == GOAT_KEEP_REVERT_WAITING || now - keep_revert->landed_at < GOAT_KEEP_REVERT_GUARD_MS)
		return keep_revert->state;
	if (input == GOAT_KEEP_REVERT_KEEP)
		keep_revert->state = GOAT_KEEP_REVERT_KEPT;
	else if (input == GOAT_KEEP_REVERT_REVERT || input == GOAT_KEEP_REVERT_BACK)
		keep_revert->state = GOAT_KEEP_REVERT_REVERTED;
	else if (input == GOAT_KEEP_REVERT_EXTEND && keep_revert->timer_ms != 0L)
	{
		keep_revert->period_ms = keep_revert->deadline - now + GOAT_KEEP_REVERT_EXTEND_MS;
		keep_revert->deadline = now + keep_revert->period_ms;
		keep_revert->extensions++;
	}
	return keep_revert->state;
}

/* expire an active non-Off countdown, including exactly at its deadline */
static enum goat_keep_revert_state goat_keep_revert_update(struct goat_keep_revert *keep_revert, long now)
{
	if (keep_revert->state == GOAT_KEEP_REVERT_COUNTING && keep_revert->timer_ms != 0L && now >= keep_revert->deadline)
		keep_revert->state = GOAT_KEEP_REVERT_REVERTED;
	return keep_revert->state;
}

/* whole display seconds remaining, rounded upward for the REVERT label */
static long goat_keep_revert_seconds(struct goat_keep_revert const *keep_revert, long now)
{
	long remaining;

	if (keep_revert->state != GOAT_KEEP_REVERT_COUNTING || keep_revert->timer_ms == 0L)
		return 0L;
	remaining = keep_revert->deadline - now;
	return remaining > 0L ? (remaining + 999L) / 1000L : 0L;
}

/* remaining length in thousandths of this period for the two-pixel bar */
static long goat_keep_revert_bar(struct goat_keep_revert const *keep_revert, long now)
{
	long remaining;

	if (keep_revert->state != GOAT_KEEP_REVERT_COUNTING || keep_revert->timer_ms == 0L || keep_revert->period_ms <= 0L)
		return 0L;
	remaining = keep_revert->deadline - now;
	if (remaining <= 0L)
		return 0L;
	return remaining >= keep_revert->period_ms ? 1000L : remaining * 1000L / keep_revert->period_ms;
}
