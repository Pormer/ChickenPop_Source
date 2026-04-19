#pragma once
enum class Layer
{
	DEFAULT,
	BACKGROUND,
	ENEMY,
	TILE,
	ACTION_TILE,
	PLAYER,
	PROJECTILE,
	UI,
	END
};

enum class PenType
{
	RED, GREEN, END
};

enum class BrushType
{
	HOLLOW, RED, GREEN, END
};

enum class FontType
{
	UI_LARGE, TITLE, UI_SMALL, UI_MIDDLE, END
};

enum class PlayMode
{
	Once, Loop, Counted
};

enum class StageMissionType {
	CoinCollect, BounceCount, END
};

enum class TeleportTex
{
	Water,
	Milk
};
