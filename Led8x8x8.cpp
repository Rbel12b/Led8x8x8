#include "Led8x8x8.h"

Led8x8x8::Led8x8x8()
{
	_setup(2, 3, 4, false, false);
}

Led8x8x8::Led8x8x8(bool Hmirror, bool Vmirror)
{
	_setup(2, 3, 4, Hmirror, Vmirror);
}

Led8x8x8::Led8x8x8(int dataPin, int clockPin, int registerPin)
{
	_setup(dataPin, clockPin, registerPin, false, false);
}

Led8x8x8::Led8x8x8(int dataPin, int clockPin, int registerPin, bool Hmirror, bool Vmirror)
{
	_setup(dataPin, clockPin, registerPin, Hmirror, Vmirror);
}

void Led8x8x8::_setup(int dataPin, int clockPin, int registerPin, bool Hmirror, bool Vmirror)
{
	_Vmirror = Vmirror;
	_Hmirror = Hmirror;
	dataP = dataPin;
	clockP = clockPin;
	registerP = registerPin;
	pinMode(dataP, OUTPUT);
	pinMode(clockP, OUTPUT);
	pinMode(registerP, OUTPUT);
	digitalWrite(registerP, LOW);
}

void Led8x8x8::renderCube(void)
{
	for (int a = 0; a < 8; a++)
	{
		for (int b = 0; b < 8; b++)
		{
			_shiftHMirror((int)cube[b][a], 1);
		}
		_shiftVMirror(0x01 << a, 1);
		_latch();
		delay(1);
	}
	return;
}

void Led8x8x8::print(byte *Data)
{
	for (int a = 0; a < 8; a++)
	{
		for (int b = 0; b < 8; b++)
		{
			_shiftHMirror(Data[8 * b + a], 1);
		}
		_shiftVMirror(0x01 << a, 1);
		_latch();
		//delay(1);
	}
	return;
}

void Led8x8x8::printChar(byte Data[])
{
	for (int b = 0; b < 8; b++)
	{
		_shiftHMirror(Data[b], 0);
		clear(6);
		_shiftVMirror(0x01 << b, 1);
		_latch();
	}
}

void Led8x8x8::_println(byte c[], byte e[], int rv, int level)
{
	int total[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
	int data1[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
	for (int a = 0; a < 8; a++)
	{
		for (int b = 0; b < 8; b++)
		{
			bool d = c[8 * a + b];
			if (d)
			{
				total[a] = total[a] + (0x01 << b);
			}
		}
	}
	for (int a = 0; a < 8; a++)
	{
		for (int b = 0; b < 8; b++)
		{
			bool d = e[8 * a + b];
			if (d)
			{
				data1[a] = data1[a] + (0x01 << b);
			}
		}
	}
	for (int b = 0; b < 8; b++)
	{
		_shiftHMirror(total[b], 1);
	}
	_shiftVMirror(0x01, 1);
	_latch();
	for (int a = 1; a < 7; a++)
	{
		for (int b = 0; b < 8; b++)
		{
			if (rv / 8 != b)
			{
				_shiftHMirror(0x00, 0);
			}
			else if (level == a)
			{
				_shiftHMirror(0x01 << rv % 8, 1);
			}
			else
			{
				_shiftHMirror(0x00, 0);
			}
		}
		_shiftVMirror(0x01 << a, 1);
		_latch();
	}
	for (int b = 0; b < 8; b++)
	{
		_shiftHMirror(data1[b], 1);
	}
	_shiftVMirror(0x80, 1);
	_latch();
}

void Led8x8x8::_latch(void)
{
	digitalWrite(registerP, HIGH);
	digitalWrite(registerP, LOW);
}

void Led8x8x8::_shiftHMirror(int data, byte bitorder)
{
	if ((bitorder && !_Hmirror) || (!bitorder && _Hmirror))
	{
		shiftOut(dataP, clockP, MSBFIRST, data);
	}
	else
	{
		shiftOut(dataP, clockP, LSBFIRST, data);
	}
}

void Led8x8x8::_shiftVMirror(int data, byte bitorder)
{
	if ((bitorder && !_Vmirror) || (!bitorder && _Vmirror))
	{
		shiftOut(dataP, clockP, MSBFIRST, data);
	}
	else
	{
		shiftOut(dataP, clockP, LSBFIRST, data);
	}
}

void Led8x8x8::fall(void)
{
	randomseed = (randomseed + random(0, analogRead(A0))) * randomseed / (randomseed - analogRead(A0) + 200);
	randomSeed(randomseed);
	_reset();
	_setRandomPath();
	for (int i = 0; i < 64; i++)
	{
		_search();
		for (int i = 1; i < 7; i++)
		{
			for (int k = 0; k < 4; k++)
			{
				_println(ledf, ledl, ID, i);
			}
		}
		ledl[ID] = 1;
		_println(ledf, ledl, ID, i);
	}
	for (int i = 0; i < 100; i++)
	{
		_println(ledf, ledl, ID, 8);
	}
}

void Led8x8x8::init(void)
{
	_reset();
}

void Led8x8x8::_reset(void)
{
	for (int i = 0; i < 64; i++)
	{
		ledf[i] = 1;
	}
	for (int i = 0; i < 64; i++)
	{
		ledl[i] = 0;
	}
	resetEffect();
}

void Led8x8x8::resetEffect(void)
{
	loading = true;
	timer = millis();
}

void Led8x8x8::_search(void)
{
	ID = randomPath[NextVal++];
	ledf[ID] = 0;
	return;
}

void Led8x8x8::_setRandomPath(void)
{
	for (int i = 0; i < 64; i++)
	{
	Generate_Random:
		randomPath[i] = random(0, 64);
		for (int n = 0; n < i; n++)
		{
			if (randomPath[n] == randomPath[i])
			{
				goto Generate_Random;
			}
		}
	}
	NextVal = 0;
	return;
}

void Led8x8x8::clear(int n)
{
	for (int i = 0; i <= n; i++)
	{
		_shiftVMirror(0x00, 0);
	}
}

void Led8x8x8::clear(void)
{
	for (int i = 0; i <= 8; i++)
	{
		_shiftVMirror(0x00, 0);
	}
	_latch();
	clearCube();
}

void Led8x8x8::fill(int n)
{
	for (int i = 0; i <= n; i++)
	{
		_shiftVMirror(0xff, 0);
		_latch();
	}
}

void Led8x8x8::rain(void)
{
	if (loading)
	{
		clearCube();
		loading = false;
	}

	if (millis() - timer > RAIN_TIME)
	{
		timer = millis();
		shift(NEG_Y);
		uint8_t numDrops = random(0, 5);
		for (uint8_t i = 0; i < numDrops; i++)
		{
			setVoxel(random(0, 8), 7, random(0, 8));
		}
	}
	renderCube();
}

void Led8x8x8::planeBoing(void)
{
	if (loading)
	{
		clearCube();
		uint8_t axis = random(0, 3);
		planePosition = random(0, 2) * 7;
		setPlane(axis, planePosition);
		if (axis == XAXIS)
		{
			if (planePosition == 0)
			{
				planeDirection = POS_X;
			}
			else
			{
				planeDirection = NEG_X;
			}
		}
		else if (axis == YAXIS)
		{
			if (planePosition == 0)
			{
				planeDirection = POS_Y;
			}
			else
			{
				planeDirection = NEG_Y;
			}
		}
		else if (axis == ZAXIS)
		{
			if (planePosition == 0)
			{
				planeDirection = POS_Z;
			}
			else
			{
				planeDirection = NEG_Z;
			}
		}
		timer = millis();
		looped = false;
		loading = false;
	}

	if (millis() - timer > PLANE_BOING_TIME)
	{
		timer = millis();
		shift(planeDirection);
		if (planeDirection % 2 == 0)
		{
			planePosition++;
			if (planePosition == 7)
			{
				if (looped)
				{
					loading = true;
				}
				else
				{
					planeDirection++;
					looped = true;
				}
			}
		}
		else
		{
			planePosition--;
			if (planePosition == 0)
			{
				if (looped)
				{
					loading = true;
				}
				else
				{
					planeDirection--;
					looped = true;
				}
			}
		}
	}
	renderCube();
}

void Led8x8x8::sendVoxels(void)
{
	if (loading)
	{
		clearCube();
		for (uint8_t x = 0; x < 8; x++)
		{
			for (uint8_t z = 0; z < 8; z++)
			{
				setVoxel(x, random(0, 2) * 7, z);
			}
		}
		loading = false;
	}

	if (millis() - timer > SEND_VOXELS_TIME)
	{
		timer = millis();
		if (!sending)
		{
			selX = random(0, 8);
			selZ = random(0, 8);
			if (getVoxel(selX, 0, selZ))
			{
				selY = 0;
				sendDirection = POS_Y;
			}
			else if (getVoxel(selX, 7, selZ))
			{
				selY = 7;
				sendDirection = NEG_Y;
			}
			sending = true;
		}
		else
		{
			if (sendDirection == POS_Y)
			{
				selY++;
				setVoxel(selX, selY, selZ);
				clearVoxel(selX, selY - 1, selZ);
				if (selY == 7)
				{
					sending = false;
				}
			}
			else
			{
				selY--;
				setVoxel(selX, selY, selZ);
				clearVoxel(selX, selY + 1, selZ);
				if (selY == 0)
				{
					sending = false;
				}
			}
		}
	}
	renderCube();
}

void Led8x8x8::woopWoop(void)
{
	if (loading)
	{
		clearCube();
		cubeSize = 2;
		cubeExpanding = true;
		loading = false;
	}

	if (millis() - timer > WOOP_WOOP_TIME)
	{
		timer = millis();
		if (cubeExpanding)
		{
			cubeSize += 2;
			if (cubeSize == 8)
			{
				cubeExpanding = false;
			}
		}
		else
		{
			cubeSize -= 2;
			if (cubeSize == 2)
			{
				cubeExpanding = true;
			}
		}
		clearCube();
	}
	drawCube(4 - cubeSize / 2, 4 - cubeSize / 2, 4 - cubeSize / 2, cubeSize);
}

void Led8x8x8::cubeJump(void)
{
	if (loading)
	{
		clearCube();
		xPos = random(0, 2) * 7;
		yPos = random(0, 2) * 7;
		zPos = random(0, 2) * 7;
		cubeSize = 8;
		cubeExpanding = false;
		loading = false;
	}

	if (millis() - timer > CUBE_JUMP_TIME)
	{
		timer = millis();
		clearCube();
		if (xPos == 0 && yPos == 0 && zPos == 0)
		{
			drawCube(xPos, yPos, zPos, cubeSize);
		}
		else if (xPos == 7 && yPos == 7 && zPos == 7)
		{
			drawCube(xPos + 1 - cubeSize, yPos + 1 - cubeSize, zPos + 1 - cubeSize, cubeSize);
		}
		else if (xPos == 7 && yPos == 0 && zPos == 0)
		{
			drawCube(xPos + 1 - cubeSize, yPos, zPos, cubeSize);
		}
		else if (xPos == 0 && yPos == 7 && zPos == 0)
		{
			drawCube(xPos, yPos + 1 - cubeSize, zPos, cubeSize);
		}
		else if (xPos == 0 && yPos == 0 && zPos == 7)
		{
			drawCube(xPos, yPos, zPos + 1 - cubeSize, cubeSize);
		}
		else if (xPos == 7 && yPos == 7 && zPos == 0)
		{
			drawCube(xPos + 1 - cubeSize, yPos + 1 - cubeSize, zPos, cubeSize);
		}
		else if (xPos == 0 && yPos == 7 && zPos == 7)
		{
			drawCube(xPos, yPos + 1 - cubeSize, zPos + 1 - cubeSize, cubeSize);
		}
		else if (xPos == 7 && yPos == 0 && zPos == 7)
		{
			drawCube(xPos + 1 - cubeSize, yPos, zPos + 1 - cubeSize, cubeSize);
		}
		if (cubeExpanding)
		{
			cubeSize++;
			if (cubeSize == 8)
			{
				cubeExpanding = false;
				xPos = random(0, 2) * 7;
				yPos = random(0, 2) * 7;
				zPos = random(0, 2) * 7;
			}
		}
		else
		{
			cubeSize--;
			if (cubeSize == 1)
			{
				cubeExpanding = true;
			}
		}
	}
	renderCube();
}

void Led8x8x8::glow(void)
{
	if (loading)
	{
		clearCube();
		glowCount = 0;
		glowing = true;
		loading = false;
	}

	if (millis() - timer > GLOW_TIME)
	{
		timer = millis();
		if (glowing)
		{
			if (glowCount < 448)
			{
				do
				{
					selX = random(0, 8);
					selY = random(0, 8);
					selZ = random(0, 8);
				} while (getVoxel(selX, selY, selZ));
				setVoxel(selX, selY, selZ);
				glowCount++;
			}
			else if (glowCount < 512)
			{
				lightCube();
				glowCount++;
			}
			else
			{
				glowing = false;
				glowCount = 0;
			}
		}
		else
		{
			if (glowCount < 448)
			{
				do
				{
					selX = random(0, 8);
					selY = random(0, 8);
					selZ = random(0, 8);
				} while (!getVoxel(selX, selY, selZ));
				clearVoxel(selX, selY, selZ);
				glowCount++;
			}
			else
			{
				clearCube();
				glowing = true;
				glowCount = 0;
			}
		}
	}
	renderCube();
}

void Led8x8x8::text(char string[], uint8_t len)
{
	if (loading)
	{
		clearCube();
		charPosition = -1;
		charCounter = 0;
		loading = false;
	}

	if (millis() - timer > TEXT_TIME)
	{
		timer = millis();

		shift(NEG_Z);
		charPosition++;

		if (charPosition == 7)
		{
			charCounter++;
			if (charCounter > len - 1)
			{
				charCounter = 0;
			}
			charPosition = 0;
		}

		if (charPosition == 0)
		{
			for (uint8_t i = 0; i < 8; i++)
			{
				// cube[i][0] = _characters[string[charCounter] - ' '][i];
			}
		}
	}
	renderCube();
}

void Led8x8x8::lit(void)
{
	if (loading)
	{
		clearCube();
		for (uint8_t i = 0; i < 8; i++)
		{
			for (uint8_t j = 0; j < 8; j++)
			{
				cube[i][j] = 0xFF;
			}
		}
		loading = false;
	}
	renderCube();
}

void Led8x8x8::setVoxel(uint8_t x, uint8_t y, uint8_t z)
{
	cube[7 - y][7 - z] |= (0x01 << x);
}

void Led8x8x8::clearVoxel(uint8_t x, uint8_t y, uint8_t z)
{
	cube[7 - y][7 - z] ^= (0x01 << x);
}

bool Led8x8x8::getVoxel(uint8_t x, uint8_t y, uint8_t z)
{
	return (cube[7 - y][7 - z] & (0x01 << x)) == (0x01 << x);
}

void Led8x8x8::setPlane(uint8_t axis, uint8_t i)
{
	for (uint8_t j = 0; j < 8; j++)
	{
		for (uint8_t k = 0; k < 8; k++)
		{
			if (axis == XAXIS)
			{
				setVoxel(i, j, k);
			}
			else if (axis == YAXIS)
			{
				setVoxel(j, i, k);
			}
			else if (axis == ZAXIS)
			{
				setVoxel(j, k, i);
			}
		}
	}
}

void Led8x8x8::shift(uint8_t dir)
{

	if (dir == POS_X)
	{
		for (uint8_t y = 0; y < 8; y++)
		{
			for (uint8_t z = 0; z < 8; z++)
			{
				cube[y][z] = cube[y][z] << 1;
			}
		}
	}
	else if (dir == NEG_X)
	{
		for (uint8_t y = 0; y < 8; y++)
		{
			for (uint8_t z = 0; z < 8; z++)
			{
				cube[y][z] = cube[y][z] >> 1;
			}
		}
	}
	else if (dir == POS_Y)
	{
		for (uint8_t y = 1; y < 8; y++)
		{
			for (uint8_t z = 0; z < 8; z++)
			{
				cube[y - 1][z] = cube[y][z];
			}
		}
		for (uint8_t i = 0; i < 8; i++)
		{
			cube[7][i] = 0;
		}
	}
	else if (dir == NEG_Y)
	{
		for (uint8_t y = 7; y > 0; y--)
		{
			for (uint8_t z = 0; z < 8; z++)
			{
				cube[y][z] = cube[y - 1][z];
			}
		}
		for (uint8_t i = 0; i < 8; i++)
		{
			cube[0][i] = 0;
		}
	}
	else if (dir == POS_Z)
	{
		for (uint8_t y = 0; y < 8; y++)
		{
			for (uint8_t z = 1; z < 8; z++)
			{
				cube[y][z - 1] = cube[y][z];
			}
		}
		for (uint8_t i = 0; i < 8; i++)
		{
			cube[i][7] = 0;
		}
	}
	else if (dir == NEG_Z)
	{
		for (uint8_t y = 0; y < 8; y++)
		{
			for (uint8_t z = 7; z > 0; z--)
			{
				cube[y][z] = cube[y][z - 1];
			}
		}
		for (uint8_t i = 0; i < 8; i++)
		{
			cube[i][0] = 0;
		}
	}
}

void Led8x8x8::drawCube(uint8_t x, uint8_t y, uint8_t z, uint8_t s)
{
	for (uint8_t i = 0; i < s; i++)
	{
		setVoxel(x, y + i, z);
		setVoxel(x + i, y, z);
		setVoxel(x, y, z + i);
		setVoxel(x + s - 1, y + i, z + s - 1);
		setVoxel(x + i, y + s - 1, z + s - 1);
		setVoxel(x + s - 1, y + s - 1, z + i);
		setVoxel(x + s - 1, y + i, z);
		setVoxel(x, y + i, z + s - 1);
		setVoxel(x + i, y + s - 1, z);
		setVoxel(x + i, y, z + s - 1);
		setVoxel(x + s - 1, y, z + i);
		setVoxel(x, y + s - 1, z + i);
	}
	renderCube();
}

void Led8x8x8::lightCube(void)
{
	for (uint8_t i = 0; i < 8; i++)
	{
		for (uint8_t j = 0; j < 8; j++)
		{
			cube[i][j] = 0xFF;
		}
	}
	renderCube();
}

void Led8x8x8::clearCube(void)
{
	for (uint8_t i = 0; i < 8; i++)
	{
		for (uint8_t j = 0; j < 8; j++)
		{
			cube[i][j] = 0;
		}
	}
	renderCube();
}