<?php
/**
 * Copyright (C) e107 Inc (e107.org), Licensed under GNU GPL (http://www.gnu.org/licenses/gpl.txt)
 * $Id$
 *
 * News default templates
 */

if (!defined('e107_INIT'))  exit;

global $sc_style;

###### Default list item (temporary) - TODO rewrite news ######
//$NEWS_MENU_TEMPLATE['list']['start']       = '<ul class="nav nav-list news-menu-months">';
//$NEWS_MENU_TEMPLATE['list']['end']         = '</ul>';

$NEWS_MENU_TEMPLATE['list']['start']       = '<div class="thumbnails">';
$NEWS_MENU_TEMPLATE['list']['end']         = '</div>';


// XXX The ListStyle template offers a listed summary of items with a minimum of 10 items per page.
// As displayed by news.php?cat.1 OR news.php?all
// {NEWSBODY} should not appear in the LISTSTYLE as it is NOT the same as what would appear on news.php (no query)

// Template/CSS to be reviewed for best bootstrap implementation
$NEWS_TEMPLATE['list']['caption']	= 'Enemy Territory {NEWSCATEGORY}';
$NEWS_TEMPLATE['list']['start']	= '{SETIMAGE: w=600&h=600&crop=1}';
$NEWS_TEMPLATE['list']['end']	= '';
$NEWS_TEMPLATE['list']['item']	= '
<div class="news-list-item">
  <div class="row">
	  <div class="col-md-4">
      <div class="list-news-image">{NEWSIMAGE: item=1}</div>
	  </div>
	  <div class="col-md-8">
      <h2 class="list-news-title">{NEWS_TITLE: link=1}</h2>
      <div class="list-news-summary">{NEWS_SUMMARY}</div>
      <div class="list-news-extemded">
        <div class="news-readmore-bar news-readmore-bar-list" aria-label="share and read more">
          <div class="news-share-icons" aria-label="share icons">
            <a class="ns-icon ns-fb" target="_blank" rel="noopener" href="https://www.facebook.com/sharer/sharer.php?u={NEWSURL}" title="Facebook"><i class="fa fa-facebook"></i></a>
            <a class="ns-icon ns-x" target="_blank" rel="noopener" href="https://twitter.com/intent/tweet?url={NEWSURL}&text={NEWS_TITLE}" title="X (Twitter)"><i class="fa fa-twitter"></i></a>
            <a class="ns-icon ns-ig ns-webshare" href="#" data-url="{NEWSURL}" data-title="{NEWS_TITLE}" title="Instagram"><i class="fa fa-instagram"></i></a>
            <a class="ns-icon ns-tt ns-webshare" href="#" data-url="{NEWSURL}" data-title="{NEWS_TITLE}" title="TikTok"><span class="ns-tt-text">TT</span></a>
            <a class="ns-icon ns-email" href="mailto:?subject={NEWS_TITLE}&body={NEWSURL}" title="Email"><i class="fa fa-envelope"></i></a>
            <a class="ns-icon ns-print" href="#" onclick="window.print();return false;" title="Print"><i class="fa fa-print"></i></a>
          </div>
          <div class="news-readmore-link">
            <a href="{NEWSURL}" class="btn btn-small btn-default">'.LAN_READ_MORE.'</a>
          </div>
        </div>
      </div>
 	  </div>
  </div>
</div>
';


// XXX As displayed by news.php (no query) or news.php?list.1.1 (ie. regular view of a particular category)
//XXX TODO GEt this looking good in the default Bootstrap theme.
/*
$NEWS_TEMPLATE['default']['item'] = '
	{SETIMAGE: w=400}
	<div class="view-item">
		<h2>{NEWS_TITLE_LINK}</h2>
		<small class="muted">
		<span class="date">{NEWSDATE=short} by <span class="author">{NEWSAUTHOR}</span></span>
		</small>

		<div class="body">
			{NEWSIMAGE}
			{NEWSBODY}
			{EXTENDED}
		</div>
		<div class="options">
			<span class="category">{NEWSCATEGORY}</span> {NEWS_AUTHOR} {NEWS_VIEWS} {NEWSTAGS} {NEWS_DATE} {EMAILICON} {PRINTICON} {PDFICON} {NEWSCOMMENTS} {ADMINOPTIONS}
		</div>
	</div>
';
*/


/* FOR NEWS ITEM ON NEWS.PHP ***********************************************************************/

// $NEWS_WRAPPER['default']['item']['NEWSIMAGE: item=1'] = '<span class="news-images-main pull-left col-xs-12 col-sm-6 col-md-6">{---}</span>';

$NEWS_TEMPLATE['default']['start']	= '<!-- Default News Template -->';

/*
 * ? MODIFICARE IMPORTANTA:
 * Am adaugat {NEWS_BODY=extended} sub {NEWS_BODY}, ca sa nu mai fie “gol” când textul e în Extended.
 */
$NEWS_TEMPLATE['default']['item'] = '
<div class="default-item">
	<h2 class="default-news-title">{NEWS_TITLE: link=1}</h2>
  <div class="row">
    <div class="col-xs-8">
      <div class="default-news-info">{NEWSDATE=short}&nbsp;&nbsp;|&nbsp;&nbsp;{NEWSCATEGORY}&nbsp;&nbsp;|&nbsp;&nbsp;{GLYPH=fa-comments-o}&nbsp;{NEWS_COMMENT_COUNT}</div>
    </div>
    <div class="col-xs-4">
      <div class="default-news-info text-right">{GLYPH=tags}&nbsp;&nbsp;{NEWSTAGS}</div>
    </div>
  </div>
  <div class="col-md-7 pull-left default-news-images-main">
    {SETIMAGE: w=800&h=600}
    {NEWSIMAGE: item=1}
  </div>
  <div class="default-news-summary lead">{NEWS_SUMMARY}</div>
  {NEWSVIDEO: item=1}

  <div class="default-news-body">
    {NEWS_BODY}
    {NEWS_BODY=extended}
  </div>

  <div class="row">
	  <div class="col-xs-9 default-news-options">{PRINTICON: class=btn btn-default}{SOCIALSHARE: type=basic}{ADMINOPTIONS: class=btn btn-default}</div>
    <div class="col-xs-3 default-news-extended">
      <div class="news-readmore-bar" aria-label="share and read more">
        <div class="news-share-icons" aria-label="share icons">
          <a class="ns-icon ns-fb" target="_blank" rel="noopener" href="https://www.facebook.com/sharer/sharer.php?u={NEWSURL}" title="Facebook"><i class="fa fa-facebook"></i></a>
          <a class="ns-icon ns-x" target="_blank" rel="noopener" href="https://twitter.com/intent/tweet?url={NEWSURL}&text={NEWS_TITLE}" title="X (Twitter)"><i class="fa fa-twitter"></i></a>
          <a class="ns-icon ns-ig ns-webshare" href="#" data-url="{NEWSURL}" data-title="{NEWS_TITLE}" title="Instagram"><i class="fa fa-instagram"></i></a>
          <a class="ns-icon ns-tt ns-webshare" href="#" data-url="{NEWSURL}" data-title="{NEWS_TITLE}" title="TikTok"><span class="ns-tt-text">TT</span></a>
          <a class="ns-icon ns-email" href="mailto:?subject={NEWS_TITLE}&body={NEWSURL}" title="Email"><i class="fa fa-envelope"></i></a>
          <a class="ns-icon ns-print" href="#" onclick="window.print();return false;" title="Print"><i class="fa fa-print"></i></a>
        </div>
        <div class="news-readmore-link">{EXTENDED}</div>
      </div>
    </div>
  </div>
</div>
';

$NEWS_TEMPLATE['default']['end']	= '';


/* FOR NEWS ITEM ON CATEGORY'S PAGE **************************************************************************/

$NEWS_TEMPLATE['category']['start']	= '
<div class="newscatitems">
  <div class="newscatitems-header news-cat-{NEWS_CATEGORY_ID}"><h2>{NEWS_CATEGORY_NAME: link=1}</h2></div>
';

$NEWS_TEMPLATE['category']['item'] = $NEWS_TEMPLATE['default']['item'];

$NEWS_TEMPLATE['category']['end'] = '
</div>
';


/* FOR EXTEND NEWS ITEM ***************************************************************************/

// $NEWS_WRAPPER['view']['item']['NEWSIMAGE: item=1'] = '<span class="news-images-main pull-left col-xs-12 col-sm-6 col-md-6">{---}</span>';

$NEWS_TEMPLATE['view']['item'] = '
<div class="view-item">
	<h2 class="view-news-title">{NEWS_TITLE: link=1}</h2>
  <div class="row">
    <div class="col-xs-8">
      <div class="view-news-info">{NEWSDATE=short}&nbsp;&nbsp;|&nbsp;&nbsp;{NEWSAUTHOR}&nbsp;&nbsp;|&nbsp;&nbsp;{NEWSCATEGORY}&nbsp;&nbsp;|&nbsp;&nbsp;{GLYPH=fa-comments-o}&nbsp;{NEWS_COMMENT_COUNT}</div>
    </div>
    <div class="col-xs-4">
      <div class="view-news-info text-right">{GLYPH=tags}&nbsp;&nbsp;{NEWSTAGS}</div>
    </div>
  </div>
  <div class="view-news-images-main">
    {SETIMAGE: w=800&h=600}
    {NEWSIMAGE: item=1}
  </div>
	<div class="view-news-summary lead">{NEWS_SUMMARY}</div>
	<div class="view-news-body">{NEWS_BODY=body}</div>
	<div class="view-news-videos-1">
		{NEWSVIDEO: item=1}
		{NEWSVIDEO: item=2}
		{NEWSVIDEO: item=3}
	</div>
  {SETIMAGE: w=400&h=400}
	<div class="row  view-news-images-1">
    <div class="col-xs-6">{NEWSIMAGE: item=2}</div>
    <div class="col-xs-6">{NEWSIMAGE: item=3}</div>
  </div>
  <div class="row view-news-images-2">
    <div class="col-xs-6">{NEWSIMAGE: item=4}</div>
    <div class="col-xs-6">{NEWSIMAGE: item=5}</div>
  </div>
  {NEWSVIDEO: item=4}
	{NEWSVIDEO: item=5}
  <div class="view-body-extended">
		{NEWS_BODY=extended}
	</div>
  <div class="view-news-options hidden-print">
		<div class="btn-group">{PRINTICON: class=btn btn-default}{SOCIALSHARE: type=basic}{ADMINOPTIONS: class=btn btn-default}</div>
	</div>
</div>
{NEWSRELATED}
<hr />
{NEWSNAVLINK}
';


/*
 * Related 'start' - Options: Core 'single' shortcodes including {SETIMAGE}
 * Related 'item' - Options: {RELATED_URL} {RELATED_IMAGE} {RELATED_TITLE} {RELATED_SUMMARY}
 * Related 'end' - Options:  Options: Core 'single' shortcodes including {SETIMAGE}
 */
/*
$NEWS_TEMPLATE['related']['start'] = "<hr><h4>".defset('LAN_RELATED', 'Related')."</h4><ul class='e-related'>";
$NEWS_TEMPLATE['related']['item'] = "<li><a href='{RELATED_URL}'>{RELATED_TITLE}</a></li>";
$NEWS_TEMPLATE['related']['end'] = "</ul>";
*/

$NEWS_TEMPLATE['related']['start'] = '
{SETIMAGE: w=400&h=400&crop=1}
<h2 class="related-news-title">'.LAN_RELATED.'</h2>
<div class="row">';

$NEWS_TEMPLATE['related']['item'] = '
  <div class="col-xs-3">
    <div class="related-news-image">
      <a href="{RELATED_URL}">{RELATED_IMAGE}</a>
    </div>
    <div class="related-news-header">
      <h4 class="related-news-caption"><a href="{RELATED_URL}">{RELATED_TITLE}</a></h4>
      <div class="related-news-summary">{RELATED_SUMMARY}</div>
    </div>
  </div>';

$NEWS_TEMPLATE['related']['end'] = '
</div>';
