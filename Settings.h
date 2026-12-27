#import <UIKit/UIKit.h>

static NSString *const kModRegionKey = @"SkyMargy_Region";
static NSString *const kModAdSkipKey = @"SkyMargy_AdSkip";
static NSString *const kModStopWordsKey = @"SkyMargy_StopWords";
static NSString *const kModLiquidGlassKey = @"SkyMargy_LiquidGlass";
static NSString *const kModCube3DKey = @"SkyMargy_Cube3D";
static NSString *const kModMotionBlurKey = @"SkyMargy_MotionBlur";

static void InitDefaultSettings(void) {
    NSUserDefaults *ud = [NSUserDefaults standardUserDefaults];
    if (![ud objectForKey:kModRegionKey]) [ud setObject:@"US" forKey:kModRegionKey];
    if (![ud objectForKey:kModAdSkipKey]) [ud setBool:YES forKey:kModAdSkipKey];
    if (![ud objectForKey:kModStopWordsKey]) {
        [ud setObject:@"rubup, ggsel, musor drop, musordrop, natria vpn, natriavpn" forKey:kModStopWordsKey];
    }
    if (![ud objectForKey:kModLiquidGlassKey]) [ud setBool:YES forKey:kModLiquidGlassKey];
    if (![ud objectForKey:kModCube3DKey]) [ud setBool:YES forKey:kModCube3DKey];
    if (![ud objectForKey:kModMotionBlurKey]) [ud setBool:YES forKey:kModMotionBlurKey];
    [ud synchronize];
}

@interface SkyMargySettingsVC : UIViewController
@end

@implementation SkyMargySettingsVC

- (void)viewDidLoad {
    [super viewDidLoad];
    InitDefaultSettings();
    self.view.backgroundColor = [UIColor colorWithWhite:0.05 alpha:0.65];

    UIBlurEffect *blur = [UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemUltraThinMaterialDark];
    UIVisualEffectView *glassBg = [[UIVisualEffectView alloc] initWithEffect:blur];
    glassBg.frame = self.view.bounds;
    [self.view addSubview:glassBg];

    CGFloat w = self.view.bounds.size.width - 40;
    CGFloat h = self.view.bounds.size.height - 120;
    UIView *card = [[UIView alloc] initWithFrame:CGRectMake(20, 60, w, h)];
    card.backgroundColor = [UIColor colorWithWhite:1.0 alpha:0.12];
    card.layer.cornerRadius = 28;
    card.layer.borderWidth = 1.2;
    card.layer.borderColor = [UIColor colorWithWhite:1.0 alpha:0.35].CGColor;
    card.clipsToBounds = YES;
    [self.view addSubview:card];

    UILabel *title = [[UILabel alloc] initWithFrame:CGRectMake(20, 20, w - 90, 34)];
    title.text = @"SkyMargy Mod";
    title.font = [UIFont systemFontOfSize:24 weight:UIFontWeightBold];
    title.textColor = [UIColor whiteColor];
    [card addSubview:title];

    UIButton *closeBtn = [UIButton buttonWithType:UIButtonTypeSystem];
    closeBtn.frame = CGRectMake(w - 60, 18, 40, 40);
    [closeBtn setTitle:@"X" forState:UIControlStateNormal];
    closeBtn.titleLabel.font = [UIFont systemFontOfSize:18 weight:UIFontWeightBold];
    [closeBtn setTitleColor:[UIColor whiteColor] forState:UIControlStateNormal];
    closeBtn.backgroundColor = [UIColor colorWithWhite:1.0 alpha:0.18];
    closeBtn.layer.cornerRadius = 20;
    [closeBtn addTarget:self action:@selector(closeTapped) forControlEvents:UIControlEventTouchUpInside];
    [card addSubview:closeBtn];

    UIScrollView *scroll = [[UIScrollView alloc] initWithFrame:CGRectMake(0, 70, w, h - 80)];
    [card addSubview:scroll];

    CGFloat y = 10;
    CGFloat cw = w - 40;

    UILabel *regLabel = [[UILabel alloc] initWithFrame:CGRectMake(20, y, cw, 24)];
    regLabel.text = @"Регион рекомендаций:";
    regLabel.textColor = [UIColor whiteColor];
    regLabel.font = [UIFont systemFontOfSize:16 weight:UIFontWeightSemibold];
    [scroll addSubview:regLabel];
    y += 32;

    NSArray *regions = @[@"US", @"KZ", @"DE", @"JP", @"KR", @"BY"];
    UISegmentedControl *seg = [[UISegmentedControl alloc] initWithItems:regions];
    seg.frame = CGRectMake(20, y, cw, 36);
    NSString *curReg = [[NSUserDefaults standardUserDefaults] stringForKey:kModRegionKey];
    NSInteger idx = [regions indexOfObject:curReg];
    seg.selectedSegmentIndex = (idx != NSNotFound) ? idx : 0;
    [seg addTarget:self action:@selector(regionChanged:) forControlEvents:UIControlEventValueChanged];
    [scroll addSubview:seg];
    y += 52;

    y = [self addToggleTo:scroll y:y width:cw title:@"Пропуск рекламы" key:kModAdSkipKey];
    y = [self addToggleTo:scroll y:y width:cw title:@"Liquid Glass" key:kModLiquidGlassKey];
    y = [self addToggleTo:scroll y:y width:cw title:@"3D-куб при свайпе" key:kModCube3DKey];
    y = [self addToggleTo:scroll y:y width:cw title:@"Motion Blur" key:kModMotionBlurKey];

    UIButton *wordsBtn = [UIButton buttonWithType:UIButtonTypeSystem];
    wordsBtn.frame = CGRectMake(20, y + 10, cw, 46);
    [wordsBtn setTitle:@"Стоп-слова рекламы" forState:UIControlStateNormal];
    [wordsBtn setTitleColor:[UIColor whiteColor] forState:UIControlStateNormal];
    wordsBtn.titleLabel.font = [UIFont systemFontOfSize:16 weight:UIFontWeightSemibold];
    wordsBtn.backgroundColor = [UIColor colorWithRed:0.2 green:0.6 blue:1.0 alpha:0.45];
    wordsBtn.layer.cornerRadius = 14;
    [wordsBtn addTarget:self action:@selector(editStopWords) forControlEvents:UIControlEventTouchUpInside];
    [scroll addSubview:wordsBtn];
    scroll.contentSize = CGSizeMake(w, y + 80);
}

- (CGFloat)addToggleTo:(UIScrollView *)scroll y:(CGFloat)y width:(CGFloat)w title:(NSString *)title key:(NSString *)key {
    UIView *row = [[UIView alloc] initWithFrame:CGRectMake(20, y, w, 50)];
    row.backgroundColor = [UIColor colorWithWhite:1.0 alpha:0.08];
    row.layer.cornerRadius = 14;
    [scroll addSubview:row];

    UILabel *lbl = [[UILabel alloc] initWithFrame:CGRectMake(14, 0, w - 80, 50)];
    lbl.text = title;
    lbl.textColor = [UIColor whiteColor];
    lbl.font = [UIFont systemFontOfSize:15 weight:UIFontWeightMedium];
    [row addSubview:lbl];

    UISwitch *sw = [[UISwitch alloc] initWithFrame:CGRectMake(w - 65, 10, 50, 30)];
    sw.on = [[NSUserDefaults standardUserDefaults] boolForKey:key];
    sw.accessibilityIdentifier = key;
    [sw addTarget:self action:@selector(switchChanged:) forControlEvents:UIControlEventValueChanged];
    [row addSubview:sw];
    return y + 60;
}

- (void)regionChanged:(UISegmentedControl *)seg {
    NSString *val = [seg titleForSegmentAtIndex:seg.selectedSegmentIndex];
    [[NSUserDefaults standardUserDefaults] setObject:val forKey:kModRegionKey];
    [[NSUserDefaults standardUserDefaults] synchronize];
}

- (void)switchChanged:(UISwitch *)sw {
    if (sw.accessibilityIdentifier) {
        [[NSUserDefaults standardUserDefaults] setBool:sw.on forKey:sw.accessibilityIdentifier];
        [[NSUserDefaults standardUserDefaults] synchronize];
    }
}

- (void)editStopWords {
    UIAlertController *alert = [UIAlertController alertControllerWithTitle:@"Стоп-слова"
                                                                   message:@"Через запятую"
                                                            preferredStyle:UIAlertControllerStyleAlert];
    [alert addTextFieldWithConfigurationHandler:^(UITextField *tf) {
        tf.text = [[NSUserDefaults standardUserDefaults] stringForKey:kModStopWordsKey];
    }];
    [alert addAction:[UIAlertAction actionWithTitle:@"OK" style:UIAlertActionStyleDefault handler:^(UIAlertAction *action) {
        NSString *txt = alert.textFields.firstObject.text;
        [[NSUserDefaults standardUserDefaults] setObject:txt forKey:kModStopWordsKey];
        [[NSUserDefaults standardUserDefaults] synchronize];
    }]];
    [alert addAction:[UIAlertAction actionWithTitle:@"Отмена" style:UIAlertActionStyleCancel handler:nil]];
    [self presentViewController:alert animated:YES completion:nil];
}

- (void)closeTapped {
    [self dismissViewControllerAnimated:YES completion:nil];
}

@end
