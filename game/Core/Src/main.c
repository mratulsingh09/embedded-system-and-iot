/* USER CODE BEGIN Includes */
#include "ssd1306.h"
#include <stdio.h>
/* USER CODE END Includes */

// (Keep your CubeMX generated declarations/SystemClock_Config/MX_I2C1_Init above here)

int main(void)
{
  /* USER CODE BEGIN 1 */
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/
  HAL_Init();
  SystemClock_Config();

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();

  /* USER CODE BEGIN 2 */
  ssd1306_Init();
  ssd1306_Fill(Black);
  ssd1306_UpdateScreen();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  int dino_y = 48;
  int dino_vy = 0;
  int is_jumping = 0;
  int obstacle_x = 128;
  int score = 0;
  char score_str[15];

  while (1)
  {
      if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13) == GPIO_PIN_RESET && !is_jumping) {
          dino_vy = -8;
          is_jumping = 1;
      }

      dino_y += dino_vy;
      if (dino_y < 48) {
          dino_vy += 1;
      } else {
          dino_y = 48;
          is_jumping = 0;
      }

      obstacle_x -= 4;
      if (obstacle_x < 0) {
          obstacle_x = 128;
          score++;
      }

      if (obstacle_x < 20 && obstacle_x > 5 && dino_y >= 38) {
          ssd1306_Fill(Black);
          ssd1306_SetCursor(25, 20);
          ssd1306_WriteString("GAME OVER", Font_7x10, White);
          ssd1306_UpdateScreen();
          HAL_Delay(2000);

          obstacle_x = 128;
          score = 0;
          dino_y = 48;
          dino_vy = 0;
          is_jumping = 0;
      }

      ssd1306_Fill(Black);
      ssd1306_Line(0, 56, 127, 56, White);
      ssd1306_DrawRectangle(10, dino_y, 18, dino_y + 8, White);
      ssd1306_DrawRectangle(obstacle_x, 44, obstacle_x + 6, 56, White);

      sprintf(score_str, "Score: %d", score);
      ssd1306_SetCursor(65, 2);
      ssd1306_WriteString(score_str, Font_6x8, White);

      ssd1306_UpdateScreen();
      HAL_Delay(33);
      /* USER CODE END WHILE */

      /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}
