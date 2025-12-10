#include "snake.h"
#include "paint.h"


#include <stdio.h>


void world_field(int world[Y_SIZE][X_SIZE], apple_t *apple,
                 snake_t *snake) {
  image_init(world, GRASS);
  add_rectangle(world, WALL, 0, 0, X_SIZE, Y_SIZE);


  add_point(world, APPLE, apple->x, apple->y);


  add_point(world, SNAKE_HEAD, snake->x[0], snake->y[0]);


  if(snake->length > 1) {
    add_points(world, SNAKE_BODY, &snake->x[1], &snake->y[1], snake->length - 1);
  }
}


void snake_init(snake_t *snake) {
  snake->length = 2;


  snake->x[0] = (X_SIZE - 2)/2 + 1;
  snake->y[0] = (Y_SIZE - 2)/2 + 1;


  snake->x[1] = snake->x[0] - 1;
  snake->y[1] = snake->y[0];


  snake->dir = RIGHT;
}


void snake_move(snake_t *snake) {
  for(int i = snake->length - 1; i > 0; i--) {
    snake->x[i] = snake->x[i - 1];
    snake->y[i] = snake->y[i - 1];
  }


  switch(snake->dir) {
    case UP:
      snake->y[0]--;
      break;
    case RIGHT:
      snake->x[0]++;
      break;
    case DOWN:
      snake->y[0]++;
      break;
    case LEFT:
      snake->x[0]--;
      break;
  }
}


void snake_turn(snake_t *snake) {
  if (kbhit()) {          // user hits key
    int input = getch();  // fetch the key value to input


    switch(input) {
      case UP_ARROW:
        snake->dir = UP;
        break;
      case RIGHT_ARROW:
        snake->dir = RIGHT;
        break;
      case DOWN_ARROW:
        snake->dir = DOWN;
        break;
      case LEFT_ARROW:
        snake->dir = LEFT;
        break;
    }
  }
}


bool snake_hit_wall(snake_t *snake) {
  if(snake->x[0] == X_SIZE - 1 || snake->x[0] == 0) {
    return true;
  }
  if(snake->y[0] == Y_SIZE - 1 || snake->y[0] == 0) {
    return true;
  }
  return false;
}


bool snake_hit_self(snake_t *snake) {
  for(int i = snake->length - 1; i > 0; i--) {
    if(snake->x[i] == snake->x[0] && snake->y[i] == snake->y[0]) {
      return true;
    }
  }
  return false;
}


void apple_new(apple_t *apple, snake_t *snake) {
  int valid = 0;


  while(!valid) {
    apple->x = rand() % (X_SIZE-2) + 1;
    apple->y = rand() % (Y_SIZE-2) + 1;


    valid = 1;


    for(int i = 0; i < snake->length; i++) {
      if(apple->x == snake->x[i] && apple->y == snake->y[i]) {
        valid = 0;
        break;
      }
    }
  }
}


bool snake_eat_apple(apple_t *apple, snake_t *snake) {
  if(apple->x == snake->x[0] && apple->y == snake->y[0]) {
    snake->length++;
    apple_new(apple, snake);
    return true;
  }
  return false;
}
