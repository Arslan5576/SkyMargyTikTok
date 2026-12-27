#import <UIKit/UIKit.h>
#import <Foundation/Foundation.h>

@interface AWEAwemeModel : NSObject
@property (nonatomic, assign) BOOL isAds;
@property (nonatomic, copy) NSString *desc;
@end

@interface AWEFeedTableViewController : UIViewController
- (void)scrollToNextVideo;
@end

static BOOL ContainsBlockedKeywords(NSString *text) {
    if (!text || text.length == 0) return NO;
    NSArray *stopWords = @[
        @"rubup",
        @"ggsel",
        @"musor drop",
        @"musordrop",
        @"natria vpn",
        @"natriavpn"
    ];
    NSString *lowerText = [text lowercaseString];
    for (NSString *word in stopWords) {
        if ([lowerText containsString:word]) {
            return YES;
        }
    }
    return NO;
}

%hook TTInstallIDManager
- (NSString *)currentRegion {
    return @"US";
}
%end

%hook AWECountryManager
- (NSString *)countryCode {
    return @"US";
}
%end

%hook AWEFeedTableViewController

- (void)tableView:(UITableView *)tableView willDisplayCell:(UITableViewCell *)cell forRowAtIndexPath:(NSIndexPath *)indexPath {
    %orig;
    
    if ([cell respondsToSelector:@selector(awemeModel)]) {
        AWEAwemeModel *model = [cell valueForKey:@"awemeModel"];
        if (model) {
            if (model.isAds || ContainsBlockedKeywords(model.desc)) {
                dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(0.15 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{
                    if ([self respondsToSelector:@selector(scrollToNextVideo)]) {
                        [self scrollToNextVideo];
                    }
                });
            }
        }
    }
}

%end
