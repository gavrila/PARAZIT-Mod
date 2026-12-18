<?php
/**
 * GamePlus theme configuration (e107 v2.3.3 / PHP 7.4)
 *
 * Adds Theme Manager -> Configure options so the admin can toggle responsive
 * behavior for mobile / tablet / desktop.
 *
 * Uses the official e107 theme_config.php pattern (config() fields + process())
 * so Theme Manager detects changes and saves correctly.
 */

if(!defined('e107_INIT'))
{
	exit;
}

class theme_gameplus implements e_theme_config
{
	/**
	 * Save posted values from config() fields.
	 *
	 * @return bool
	 */
	public function process()
	{
		$pref = e107::getConfig('core');
		$current = $pref->get('sitetheme_pref');
		if(!is_array($current))
		{
			$current = array();
		}

		$new = $current;
		$new['resp_mobile']  = isset($_POST['gameplus_resp_mobile'])  ? 1 : 0;
		$new['resp_tablet']  = isset($_POST['gameplus_resp_tablet'])  ? 1 : 0;
		$new['resp_desktop'] = isset($_POST['gameplus_resp_desktop']) ? 1 : 0;

		// News article font sizes (News -> View)
		$titlePx = isset($_POST['gameplus_news_title_px']) ? (int) $_POST['gameplus_news_title_px'] : 12;
		$bodyPx  = isset($_POST['gameplus_news_body_px'])  ? (int) $_POST['gameplus_news_body_px']  : 10;

		// Clamp to safe limits
		if($titlePx < 8)  { $titlePx = 8; }
		if($titlePx > 24) { $titlePx = 24; }
		if($bodyPx  < 8)  { $bodyPx  = 8; }
		if($bodyPx  > 24) { $bodyPx  = 24; }

		$new['news_title_px'] = $titlePx;
		$new['news_body_px']  = $bodyPx;

		if($new !== $current)
		{
			$pref->set('sitetheme_pref', $new);
			$pref->save(false, true, false);
			return true;
		}

		return false;
	}

	/**
	 * Define fields shown in Theme Manager -> Configure.
	 *
	 * @return array
	 */
	public function config()
	{
		$frm = e107::getForm();

		// Defaults: ON (1)
		$curMobile  = (int) e107::getThemePref('resp_mobile', 1);
		$curTablet  = (int) e107::getThemePref('resp_tablet', 1);
		$curDesktop = (int) e107::getThemePref('resp_desktop', 1);
		$curTitlePx = (int) e107::getThemePref('news_title_px', 12);
		$curBodyPx  = (int) e107::getThemePref('news_body_px', 10);

		$var = array();

		$var[0]['caption'] = 'Responsive: Mobile (<768px)';
		$var[0]['html']    = $frm->checkbox('gameplus_resp_mobile', 1, $curMobile, array('label' => 'Enable responsive layout on phones'));
		$var[0]['help']    = 'Disable to keep the desktop column layout on phones (fixed viewport + grid overrides).';

		$var[1]['caption'] = 'Responsive: Tablet (768–991px)';
		$var[1]['html']    = $frm->checkbox('gameplus_resp_tablet', 1, $curTablet, array('label' => 'Enable responsive layout on tablets'));
		$var[1]['help']    = 'Disable to keep the desktop column layout on tablets.';

		$var[2]['caption'] = 'Responsive: Desktop (≥992px)';
		$var[2]['html']    = $frm->checkbox('gameplus_resp_desktop', 1, $curDesktop, array('label' => 'Enable responsive container sizing on desktop'));
		$var[2]['help']    = 'Disable to force a fixed large container width on desktop.';

		// --- News article font sizes (News -> View) ---
		$var[3]['caption'] = 'News article: Title size (px)';
		$var[3]['html']    = "
			<div style='display:flex; align-items:center; gap:10px; max-width:420px;'>
				<input type='range' min='8' max='24' step='1' name='gameplus_news_title_px' value='".(int)$curTitlePx."' oninput=\"this.nextElementSibling.value=this.value\" style='flex:1;' />
				<output style='min-width:38px; text-align:right;'>".(int)$curTitlePx."</output>
			</div>
		";
		$var[3]['help']    = 'Controls the font size of the news article title on the full article page (news view). Range: 8–24px.';

		$var[4]['caption'] = 'News article: Content size (px)';
		$var[4]['html']    = "
			<div style='display:flex; align-items:center; gap:10px; max-width:420px;'>
				<input type='range' min='8' max='24' step='1' name='gameplus_news_body_px' value='".(int)$curBodyPx."' oninput=\"this.nextElementSibling.value=this.value\" style='flex:1;' />
				<output style='min-width:38px; text-align:right;'>".(int)$curBodyPx."</output>
			</div>
		";
		$var[4]['help']    = 'Controls the font size of the article content on the full article page (news view). Range: 8–24px.';

		return $var;
	}

	public function help()
	{
		return "<div class='well'><strong>GamePlus Theme Options</strong><br />Use the toggles above to enable/disable responsive behavior per device range.</div>";
	}
}
