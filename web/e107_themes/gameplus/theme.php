<?php

/**
 * e107 website system
 *
 * Copyright (C) 2008-2017 e107 Inc (e107.org)
 * Released under the terms and conditions of the
 * GNU General Public License (http://www.gnu.org/licenses/gpl.txt)
 *
 * @file
 * Game Plus Theme for e107 v2.x.
 */

if(!defined('e107_INIT')) { exit; }

// [multilanguage]
e107::lan('theme'); // loads e107_themes/CURRENT_THEME/languages/English.php (when English is selected)

define("BOOTSTRAP", 3);
define("FONTAWESOME", 4);

/**
 * Theme Manager options (Theme Preferences)
 *
 * Configured in theme_config.php (Theme Manager -> Configure)
 * so the admin can toggle responsive behavior per device range.
 */
$gpThemePrefs = e107::getConfig('core')->get('sitetheme_pref');
if(!is_array($gpThemePrefs))
{
	$gpThemePrefs = array();
}

// Compatibility: some setups store under sitetheme_pref[themeFolder].
$gpThemeFolder = basename(__DIR__);
if(isset($gpThemePrefs[$gpThemeFolder]) && is_array($gpThemePrefs[$gpThemeFolder]))
{
	$gpThemePrefs = $gpThemePrefs[$gpThemeFolder];
}

$gpRespMobile  = (int) (isset($gpThemePrefs['resp_mobile'])  ? $gpThemePrefs['resp_mobile']  : e107::getThemePref('resp_mobile', 1));   // < 768px
$gpRespTablet  = (int) (isset($gpThemePrefs['resp_tablet'])  ? $gpThemePrefs['resp_tablet']  : e107::getThemePref('resp_tablet', 1));   // 768-991px
$gpRespDesktop = (int) (isset($gpThemePrefs['resp_desktop']) ? $gpThemePrefs['resp_desktop'] : e107::getThemePref('resp_desktop', 1));  // >= 992px

// News article font sizes (Theme Manager -> Configure)
$gpNewsTitlePx = (int) (isset($gpThemePrefs['news_title_px']) ? $gpThemePrefs['news_title_px'] : e107::getThemePref('news_title_px', 12));
$gpNewsBodyPx  = (int) (isset($gpThemePrefs['news_body_px'])  ? $gpThemePrefs['news_body_px']  : e107::getThemePref('news_body_px', 10));

// Clamp to safe limits
if($gpNewsTitlePx < 8)  { $gpNewsTitlePx = 8; }
if($gpNewsTitlePx > 24) { $gpNewsTitlePx = 24; }
if($gpNewsBodyPx  < 8)  { $gpNewsBodyPx  = 8; }
if($gpNewsBodyPx  > 24) { $gpNewsBodyPx  = 24; }

// If mobile/tablet responsiveness is disabled, use a fixed viewport so the layout doesn't reflow.
if(!$gpRespMobile || !$gpRespTablet)
{
	define('VIEWPORT', "width=1024, initial-scale=1.0");
}
else
{
	define('VIEWPORT', "width=device-width, initial-scale=1.0");
}

e107::library('load', 'bootstrap');
e107::library('load', 'fontawesome');

// CDN provider for Bootswatch.
$cndPref = e107::pref('theme', 'cdn', 'cdnjs');

switch($cndPref) {

	case "jsdelivr":
	//	e107::css('url', 'https://cdn.jsdelivr.net/bootstrap/3.3.7/css/bootstrap.min.css');
	//	e107::css('url',    'https://cdn.jsdelivr.net/fontawesome/4.7.0/css/font-awesome.min.css');
	//	e107::js("footer", "https://cdn.jsdelivr.net/bootstrap/3.3.6/js/bootstrap.min.js", 'jquery');
	break;			
	
	case "cdnjs":
	default:
	//	e107::css('url', 'https://cdnjs.cloudflare.com/ajax/libs/twitter-bootstrap/3.3.7/css/bootstrap.min.css');
	//	e107::css('url', 'https://cdnjs.cloudflare.com/ajax/libs/font-awesome/4.7.0/css/font-awesome.min.css');
	//	e107::js("footer", "https://cdnjs.cloudflare.com/ajax/libs/twitter-bootstrap/3.3.7/js/bootstrap.min.js", 'jquery', 2);

}

/* @example prefetch  */
//e107::link(array('rel'=>'prefetch', 'href'=>THEME.'images/browsers.png'));

e107::css("theme", 			"css/animate.css"); 
e107::js("theme", 			"js/custom.js");

// Responsive toggles (Theme Manager -> Configure)
// When disabled, apply minimal Bootstrap 3 overrides so the layout keeps desktop columns.
$gpCss = '';

// News -> View font sizes (title + content)
$gpCss .= "\n/* GamePlus: news view font sizes (Theme Manager sliders) */\n";
$gpCss .= ".view-item h2.view-news-title{font-size:".$gpNewsTitlePx."px !important; line-height:1.3;}\n";
$gpCss .= ".view-item .view-news-summary, .view-item .view-news-body, .view-item .view-body-extended{font-size:".$gpNewsBodyPx."px !important; line-height:1.45;}\n";

if(!$gpRespMobile)
{
	$gpCss .= "\n/* GamePlus: disable responsive on mobile (<768px) */\n";
	$gpCss .= "@media (max-width: 767px){\n";
	$gpCss .= "\t.container{width:970px !important;}\n";
	// Keep navbar expanded (no collapse)
	$gpCss .= "\t.navbar-toggle{display:none !important;}\n";
	$gpCss .= "\t.navbar-collapse{display:block !important; height:auto !important; overflow:visible !important;}\n";
	$gpCss .= "\t.navbar-collapse.collapse{display:block !important;}\n";
	// Force md grid widths even on xs
	$gpCss .= "\t[class^='col-md-'], [class*=' col-md-']{float:left;}\n";
	$gpCss .= "\t.col-md-1{width:8.33333333% !important;}\n";
	$gpCss .= "\t.col-md-2{width:16.66666667% !important;}\n";
	$gpCss .= "\t.col-md-3{width:25% !important;}\n";
	$gpCss .= "\t.col-md-4{width:33.33333333% !important;}\n";
	$gpCss .= "\t.col-md-5{width:41.66666667% !important;}\n";
	$gpCss .= "\t.col-md-6{width:50% !important;}\n";
	$gpCss .= "\t.col-md-7{width:58.33333333% !important;}\n";
	$gpCss .= "\t.col-md-8{width:66.66666667% !important;}\n";
	$gpCss .= "\t.col-md-9{width:75% !important;}\n";
	$gpCss .= "\t.col-md-10{width:83.33333333% !important;}\n";
	$gpCss .= "\t.col-md-11{width:91.66666667% !important;}\n";
	$gpCss .= "\t.col-md-12{width:100% !important;}\n";
	$gpCss .= "}\n";
}

if(!$gpRespTablet)
{
	$gpCss .= "\n/* GamePlus: disable responsive on tablet (768-991px) */\n";
	$gpCss .= "@media (min-width: 768px) and (max-width: 991px){\n";
	$gpCss .= "\t.container{width:970px !important;}\n";
	$gpCss .= "\t.navbar-toggle{display:none !important;}\n";
	$gpCss .= "\t.navbar-collapse{display:block !important; height:auto !important; overflow:visible !important;}\n";
	$gpCss .= "\t.navbar-collapse.collapse{display:block !important;}\n";
	$gpCss .= "\t[class^='col-md-'], [class*=' col-md-']{float:left;}\n";
	$gpCss .= "\t.col-md-1{width:8.33333333% !important;}\n";
	$gpCss .= "\t.col-md-2{width:16.66666667% !important;}\n";
	$gpCss .= "\t.col-md-3{width:25% !important;}\n";
	$gpCss .= "\t.col-md-4{width:33.33333333% !important;}\n";
	$gpCss .= "\t.col-md-5{width:41.66666667% !important;}\n";
	$gpCss .= "\t.col-md-6{width:50% !important;}\n";
	$gpCss .= "\t.col-md-7{width:58.33333333% !important;}\n";
	$gpCss .= "\t.col-md-8{width:66.66666667% !important;}\n";
	$gpCss .= "\t.col-md-9{width:75% !important;}\n";
	$gpCss .= "\t.col-md-10{width:83.33333333% !important;}\n";
	$gpCss .= "\t.col-md-11{width:91.66666667% !important;}\n";
	$gpCss .= "\t.col-md-12{width:100% !important;}\n";
	$gpCss .= "}\n";
}

if(!$gpRespDesktop)
{
	$gpCss .= "\n/* GamePlus: disable responsive on desktop (>=992px) - force large container */\n";
	$gpCss .= "@media (min-width: 992px){.container{width:1170px !important;}}\n";
}

// News article font sizes (news.php?item.*) - controlled in Theme Manager -> Configure
$gpCss .= "\n/* GamePlus: news article font sizes */\n";
$gpCss .= ".view-item h2.view-news-title{font-size:".$gpNewsTitlePx."px !important; line-height:1.3;}\n";
$gpCss .= ".view-item .view-news-body, .view-item .view-body-extended, .view-item .view-news-summary{font-size:".$gpNewsBodyPx."px !important; line-height:1.4;}\n";

if(!empty($gpCss))
{
	e107::css('inline', $gpCss);
}
                 

e107::js("footer-inline", 	"$('.e-tip').tooltip({container: 'body'})"); // activate bootstrap tooltips. 

// Legacy Stuff.
define('OTHERNEWS_COLS',false); // no tables, only divs. 
define('OTHERNEWS_LIMIT', 3); // Limit to 3. 
define('OTHERNEWS2_COLS',false); // no tables, only divs. 
define('OTHERNEWS2_LIMIT', 3); // Limit to 3.

// Theme disclaimer is displayed in your site disclaimer appended to the site disclaimer text.
// Uncomment the line below to set a theme disclaimer (remove the // ).
define('THEME_DISCLAIMER', "<br />".LAN_THEME_6.""); 

// applied before every layout.
// $LAYOUT['_header_'] = "";

// applied after every layout. 
// $LAYOUT['_footer_'] = "";

$LAYOUT = array();

// Default Header layout for ALL layouts
$LAYOUT['_header_'] = "
<div id='header'>
  <div class='container header-inner'>
    <div class='row'>
      <div class='col-md-12'>
        <div id='theme-banner'>
          <a href='{SITEURL}' title='{SITENAME}'><img src='{THEME}images/baner.png' alt='{SITENAME}' /></a>
        </div>
      </div>
    </div>
  </div>
  <div class='navigation-wrap'>
    <div class='container'>
      {NAVIGATION=main}
    </div>
  </div>
</div>
";


// Default Footer layout for ALL layouts
$LAYOUT['_footer_'] = "
<div id='footer'>
  <div id='footer-menus'>
    <div class='container'>
      <div class='row'>
        <div class='col-md-3'>
          {SETSTYLE=bottomcol}
          {MENU=6}
        </div>
        <div class='col-md-3'>
          {SETSTYLE=bottomcol}
          {MENU=7}
        </div>
        <div class='col-md-3'>
          {SETSTYLE=bottomcol}
          {MENU=8}
        </div>
      </div>
    </div>
  </div>
  <div id='footer-info'> 
    <div class='container'>
      <div class='row'>
        <div class='col-md-12'>
          {THEME_DISCLAIMER}
        </div>
      </div>
    </div>
  </div>
  <div id='credits'>
    <div class='container'>
      <div class='row'>
        <div class='col-md-12'>
          {SITEDISCLAIMER}
        </div>
      </div>
    </div>
  </div>
</div>
";

// Default layout 
$LAYOUT['gameplus_default'] =  "
<div id='main-content' class='container'>
<div class='row'>
    <div class='col-md-3'>
      <div class='leftcol'>
        {SETSTYLE=leftcol}
        {MENU=1}
      </div>
    </div>
    <div class='col-md-6'>
      <div class='centercol'>
        {SETSTYLE=centercol}
  </div>
    </div>
    <div class='col-md-6'>
          {MENU=5}
      <div class='centercol'>
        {SETSTYLE=centercol}


{---}
      </div>
    </div>
    <div class='col-md-3'>
      <div class='rightcol'>
        {SETSTYLE=rightcol}
        {MENU=2}
        {MENU=4}
      </div>
    </div>
  </div>
</div>    
";


// Forum layout 
$LAYOUT['gameplus_full_width'] =  "
<div id='main-content' class='container'>
  <div class='row'>
    <div class='col-md-12'>
      <div class='centercol'>
        {SETSTYLE=centercol}
{---}
      </div>
    </div>
  </div>
</div>    
";



function rand_tag(){
        $tags = file(e_BASE."files/taglines.txt");
        return stripslashes(htmlspecialchars($tags[rand(0, count($tags))]));
}


//        [newsstyle]
/* NEWSSTYLE IS UNUSED FOR NOW */
/* NEWSSTYLE IS IN THEME FOLDER/TEMPLATES/NEWS/news_template.php */

      

//  [list of news category]
/* NEWSLISTSTYLE IS UNUSED FOR NOW */
/* NEWSLISTSTYLE IS IN THEME FOLDER/TEMPLATES/NEWS/news_template.php */



// define('ICONPRINTPDF', 'pdf.png');
// define('ICONMAIL', 'email.png');
// define('ICONPRINT', 'printer.png');
// define('ICONSTYLE', 'float: left; border:0');
define('COMMENTLINK', 	e107::getParser()->toGlyph('fa-comment'));
define('COMMENTOFFSTRING', LAN_THEME_2);
define('PRE_EXTENDEDSTRING', '');
define('EXTENDEDSTRING', LAN_THEME_3);
define('POST_EXTENDEDSTRING', '');
define('TRACKBACKSTRING', LAN_THEME_7);
define('TRACKBACKBEFORESTRING', '&nbsp;|&nbsp;');


// linkstyle
/* LINKSTYLE IS UNUSED FOR NOW */
/* LINKSTYLE IS IN THEME FOLDER/TEMPLATES/navigation_template.php */


/**
 * @param string $caption
 * @param string $text
 * @param string $id : id of the current render
 * @param array $info : current style and other menu data. 
 */ 


 function tablestyle($caption, $text, $id='', $info=array()){

//	global $style; // no longer needed.

  $style = $info['setStyle'];
  
  echo "<!-- tablestyle: style=".$style." id=".$id." -->\n\n";
	
	$type = $style;

	//@todo a switch will be faster than all these elseif statements. 
	
	switch($style){
  
    case "slider":
      echo "<div class='slider-box'>
              <div class='slider-box-body'>{$text}</div>
            </div>";
    break;
    
    case "leftcol":
      echo "<div class='leftmenu-box'>
              <div class='leftmenu-box-title'>             		                                                      
                <h2>{$caption}</h2>
              </div>
              <div class='leftmenu-box-body'>{$text}</div>                                                     
            </div>";
    break;
    
    case "centercol":
      echo "<div class='centermenu-box'>                             
              <div class='centermenu-box-title'>             		                                                      
                <h2>{$caption}</h2>
              </div>
              <div class='centermenu-box-body'>{$text}</div>
            </div>";
    break;
    
    case "rightcol":
      echo "<div class='rightmenu-box'>
              <div class='rightmenu-box-title'>             		                                                      
                <h2>{$caption}</h2>
              </div>
              <div class='rightmenu-box-body'>{$text}</div>                                                     
            </div>";
    break;
    
    case "bottomcol":
      echo "<div class='footermenu-box'>
              <div class='footermenu-box-title'>             		                                                      
                <h2>{$caption}</h2>
              </div>
              <div class='footermenu-box-body'>{$text}</div>
            </div>";
    break;
    
    default: 
      echo "<div class='othermenu-box'>
		          <div class='othermenu-box-title'>
                <h2>{$caption}</h2>
              </div>	                                 
              <div class='othermenu-box-body'>{$text}</div>                       
            </div>";
	}
}
    

// chatbox post style
// $CHATBOXSTYLE in THEME FOLDER/templates/chatbox_menu/chat_template.php    


// Image Version Example
// $SEARCH_SHORTCODE in THEME FOLDER/search_template.php

?>

