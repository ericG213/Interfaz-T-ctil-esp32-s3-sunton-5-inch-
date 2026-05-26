#include <Arduino.h>
#include <Wire.h>
#include <lv_conf.h>
#include <lvgl.h>
#include "gui.h"
#include "ui.h"
#include "../gfx/LGFX_ESP32S3_RGB_MakerfabsParallelTFTwithTouch70.h"
#include "ui_events.h"
// definicion de los pines de salida 
#define sali_PIN1 11
#define sali_PIN2 12
#define sali_PIN3 13
//#define sali_PIN 13
volatile bool electro1state  = false;
volatile bool electro2state  = false;
volatile bool electro3state  = false;
static const char* TAG = "gui";

static const uint16_t screenWidth  = 800;
static const uint16_t screenHeight = 480;

static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[2][ screenWidth * 10 ];

LGFX gfx;

/* Display flushing */
void my_disp_flush( lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p )
{
    if (gfx.getStartCount() == 0)
    {   // Processing if not yet started
        gfx.startWrite();
    }
    gfx.pushImageDMA( area->x1
                    , area->y1
                    , area->x2 - area->x1 + 1
                    , area->y2 - area->y1 + 1
                    , ( lgfx::rgb565_t* )&color_p->full);
    lv_disp_flush_ready( disp );
}


/*Read the touchpad*/
void my_touchpad_read( lv_indev_drv_t * indev_driver, lv_indev_data_t * data )
{
    uint16_t touchX, touchY;

    data->state = LV_INDEV_STATE_REL;

    if( gfx.getTouch( &touchX, &touchY ) )
    {
        data->state = LV_INDEV_STATE_PR;

        /*Set the coordinates*/
        data->point.x = touchX;
        data->point.y = touchY;
    }
}

void change_1(bool state) {
    digitalWrite(sali_PIN1, state); // Actualiza el estado del pin 19 con el estado del interruptor switch1
}
void change_2(bool state) {
    digitalWrite(sali_PIN2, state); // Actualiza el estado del pin 19 con el estado del interruptor switch1
}
void change_3(bool state) {
    digitalWrite(sali_PIN3, state); // Actualiza el estado del pin 19 con el estado del interruptor switch1
}

static void event1(lv_event_t* event)
{
    lv_obj_t* obj = lv_event_get_target(event);
    if (lv_event_get_code(event) == LV_EVENT_VALUE_CHANGED)
    {
        electro1state = lv_obj_has_state(obj, LV_STATE_CHECKED);
        change_1(electro1state); // Llama a la función change_1 con el nuevo estado del interruptor switch1
    }
}
static void event2(lv_event_t* event)
{
    lv_obj_t* obj = lv_event_get_target(event);
    if (lv_event_get_code(event) == LV_EVENT_VALUE_CHANGED)
    {
        electro2state = lv_obj_has_state(obj, LV_STATE_CHECKED);
        change_2(electro2state); // Llama a la función change_1 con el nuevo estado del interruptor switch1
    }
}
static void event3(lv_event_t* event)
{
    lv_obj_t* obj = lv_event_get_target(event);
    if (lv_event_get_code(event) == LV_EVENT_VALUE_CHANGED)
    {
        electro3state = lv_obj_has_state(obj, LV_STATE_CHECKED);
        change_3(electro3state); // Llama a la función change_1 con el nuevo estado del interruptor switch1
    }
}

/**
 * @brief  
 *
 */
void gui_start(){

  // ----------- GFX -------------
  gfx.begin();
//  gfx.setColorDepth(16);
  gfx.setBrightness(127);


  lv_init();
  lv_disp_draw_buf_init( &draw_buf, buf[0], buf[1], screenWidth * 10 );

  /*Initialize the display*/
  static lv_disp_drv_t disp_drv;
  lv_disp_drv_init( &disp_drv );
  disp_drv.hor_res = screenWidth;
  disp_drv.ver_res = screenHeight;
  disp_drv.flush_cb = my_disp_flush;
  disp_drv.draw_buf = &draw_buf;
  lv_disp_drv_register( &disp_drv );

  /*Initialize the input device driver*/
  static lv_indev_drv_t indev_drv;
  lv_indev_drv_init( &indev_drv );
  indev_drv.type = LV_INDEV_TYPE_POINTER;
  indev_drv.read_cb = my_touchpad_read;
  lv_indev_drv_register( &indev_drv );

  pinMode(sali_PIN1, OUTPUT);
  digitalWrite(sali_PIN1, LOW);
  pinMode(sali_PIN2, OUTPUT);
  digitalWrite(sali_PIN2, LOW);
  pinMode(sali_PIN3, OUTPUT);
  digitalWrite(sali_PIN1, LOW);

  ui_init();

   lv_obj_add_event_cb(ui_Switch1, (lv_event_cb_t)event1, LV_EVENT_VALUE_CHANGED, NULL);
   lv_obj_add_event_cb(ui_Switch2, (lv_event_cb_t)event2, LV_EVENT_VALUE_CHANGED, NULL);
   lv_obj_add_event_cb(ui_Switch3, (lv_event_cb_t)event3, LV_EVENT_VALUE_CHANGED, NULL);
 
}

void loop() {
  lv_timer_handler();
  
  delay(5);
}


