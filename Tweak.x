#import <QuartzCore/QuartzCore.h>
#import "Settings.h"

@interface AWEAwemeModel : NSObject
@property (nonatomic, assign) BOOL isAds;
@property (nonatomic, copy) NSString *desc;
@end

@interface AWEFeedTableViewController : UIViewController
- (void)scrollToNextVideo;
@end

static BOOL ContainsBlockedKeywords(NSString *text) {
    if (!text || text.length == 0) return NO;
    NSString *rawWords = [[NSUserDefaults standardUserDefaults] stringForKey:kModStopWordsKey];
    NSArray *stopWords = [rawWords componentsSeparatedByString:@","];
    NSString *lowerText = [text lowercaseString];
    for (NSString *raw in stopWords) {
        NSString *word = [[raw stringByTrimmingCharactersInSet:[NSCharacterSet whitespaceAndNewlineCharacterSet]] lowercaseString];
        if (word.length > 0 && [lowerText containsString:word]) return YES;
    }
    return NO;
}

%hook TTInstallIDManager
- (NSString *)currentRegion {
    InitDefaultSettings();
    return [[NSUserDefaults standardUserDefaults] stringForKey:kModRegionKey] ?: @"US";
}
%end

%hook AWECountryManager
- (NSString *)countryCode {
    InitDefaultSettings();
    return [[NSUserDefaults standardUserDefaults] stringForKey:kModRegionKey] ?: @"US";
}
%end

%hook UITabBar
- (void)layoutSubviews {
    %orig;
    InitDefaultSettings();
    if (![[NSUserDefaults standardUserDefaults] boolForKey:kModLiquidGlassKey]) return;
    if (![self viewWithTag:98765]) {
        self.backgroundImage = [UIImage new];
        self.shadowImage = [UIImage new];
        self.backgroundColor = [UIColor clearColor];
        UIBlurEffect *blur = [UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemUltraThinMaterialDark];
        UIVisualEffectView *glass = [[UIVisualEffectView alloc] initWithEffect:blur];
        glass.tag = 98765;
        glass.frame = CGRectInset(self.bounds, 12, 4);
        glass.layer.cornerRadius = 24;
        glass.layer.borderWidth = 1.0;
        glass.layer.borderColor = [UIColor colorWithWhite:1.0 alpha:0.28].CGColor;
        glass.clipsToBounds = YES;
        glass.userInteractionEnabled = NO;
        [self insertSubview:glass atIndex:0];
    }
}
%end

%hook AWEFeedTableViewController

- (void)viewDidLoad {
    %orig;
    InitDefaultSettings();
    UITapGestureRecognizer *threeTap = [[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(openSkyMargyMenu)];
    threeTap.numberOfTouchesRequired = 3;
    [self.view addGestureRecognizer:threeTap];
}

%new
- (void)openSkyMargyMenu {
    SkyMargySettingsVC *vc = [[SkyMargySettingsVC alloc] init];
    vc.modalPresentationStyle = UIModalPresentationOverFullScreen;
    [self presentViewController:vc animated:YES completion:nil];
}

- (void)tableView:(UITableView *)tableView willDisplayCell:(UITableViewCell *)cell forRowAtIndexPath:(NSIndexPath *)indexPath {
    %orig;
    if (![[NSUserDefaults standardUserDefaults] boolForKey:kModAdSkipKey]) return;
    if ([cell respondsToSelector:@selector(awemeModel)]) {
        AWEAwemeModel *model = [cell valueForKey:@"awemeModel"];
        if (model && (model.isAds || ContainsBlockedKeywords(model.desc))) {
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(0.15 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{
                if ([self respondsToSelector:@selector(scrollToNextVideo)]) [self scrollToNextVideo];
            });
        }
    }
}

- (void)scrollViewDidScroll:(UIScrollView *)scrollView {
    %orig;
    BOOL useCube = [[NSUserDefaults standardUserDefaults] boolForKey:kModCube3DKey];
    BOOL useBlur = [[NSUserDefaults standardUserDefaults] boolForKey:kModMotionBlurKey];
    if (!useCube && !useBlur) return;
    if ([scrollView isKindOfClass:[UITableView class]]) {
        UITableView *tv = (UITableView *)scrollView;
        CGFloat h = tv.bounds.size.height;
        if (h <= 0) return;
        for (UITableViewCell *cell in tv.visibleCells) {
            CGFloat p = (cell.frame.origin.y - tv.contentOffset.y) / h;
            if (useCube) {
                CATransform3D t = CATransform3DIdentity;
                t.m34 = -1.0 / 600.0;
                cell.layer.transform = CATransform3DRotate(t, p * 1.3, 1.0, 0.0, 0.0);
            } else {
                cell.layer.transform = CATransform3DIdentity;
            }
            if (useBlur) {
                UIView *bo = [cell.contentView viewWithTag:77665];
                if (!bo) {
                    bo = [[UIVisualEffectView alloc] initWithEffect:[UIBlurEffect effectWithStyle:UIBlurEffectStyleRegular]];
                    bo.tag = 77665;
                    bo.frame = cell.contentView.bounds;
                    bo.userInteractionEnabled = NO;
                    [cell.contentView addSubview:bo];
                }
                bo.alpha = MIN(fabs(p) * 1.8, 1.0) * 0.55;
            }
        }
    }
}

- (void)scrollViewDidEndDecelerating:(UIScrollView *)scrollView {
    %orig;
    [self resetCellsVisualEffects:scrollView];
}

%new
- (void)resetCellsVisualEffects:(UIScrollView *)scrollView {
    if ([scrollView isKindOfClass:[UITableView class]]) {
        for (UITableViewCell *cell in ((UITableView *)scrollView).visibleCells) {
            cell.layer.transform = CATransform3DIdentity;
            UIView *bo = [cell.contentView viewWithTag:77665];
            if (bo) bo.alpha = 0.0;
        }
    }
}

%end
