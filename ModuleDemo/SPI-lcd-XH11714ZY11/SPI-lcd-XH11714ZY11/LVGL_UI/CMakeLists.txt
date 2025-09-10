SET(SOURCES screens/ui_ScreenMain.c
    ui.c
    components/ui_comp_hook.c
    ui_helpers.c
    ui_events.c
    images/ui_img_img_pumpredarrow_png.c
    images/ui_img_img_bluetooth2_png.c
    images/ui_img_img_bluetooth3_png.c
    images/ui_img_img_home2_png.c
    images/ui_img_img_setting2_png.c
    fonts/ui_font_FontMainBig.c
    fonts/ui_font_FontMainMed.c
    fonts/ui_font_FontMainMin.c
    fonts/ui_font_FontMainMmin.c
    fonts/ui_font_FontScrMainMmmin.c)

add_library(ui ${SOURCES})
