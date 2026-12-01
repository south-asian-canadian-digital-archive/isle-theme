<?php

declare(strict_types=1);

/**
 * @file
 * Pages that show an embedded exhibit (embedded_exhibits module).
 *
 * The exhibit renders its own heading and sets its own width, so on its pages
 * the theme drops the page title, the author line, the /exhibits listing intro
 * and the content width cap.
 */

use Drupal\embedded_exhibits\ExhibitUsage;
use Drupal\node\NodeInterface;

/**
 * The node of the current page, if the page shows an embedded exhibit.
 */
function _sacda_embedded_exhibit_node(): ?NodeInterface {
  $route_match = \Drupal::routeMatch();
  if (!in_array($route_match->getRouteName(), ['entity.node.canonical', 'embedded_exhibits.page'], TRUE)) {
    return NULL;
  }
  $node = $route_match->getParameter('node');
  if (!$node instanceof NodeInterface || !class_exists(ExhibitUsage::class)) {
    return NULL;
  }
  return ExhibitUsage::firstItem($node) ? $node : NULL;
}

/**
 * Removes the page title block from a page that shows an embedded exhibit.
 */
function _sacda_embedded_exhibit_preprocess_page(array &$variables): void {
  if (!_sacda_embedded_exhibit_node()) {
    return;
  }
  foreach (['highlighted', 'content_above', 'content'] as $region) {
    foreach ($variables['page'][$region] ?? [] as $key => $block) {
      if (is_array($block) && ($block['#plugin_id'] ?? NULL) === 'page_title_block') {
        unset($variables['page'][$region][$key]);
      }
    }
  }
}

/**
 * Shows only the exhibit on the node a page shows as an embedded exhibit.
 *
 * The thumbnail, description and other fields are for listings and link
 * previews; the exhibit renders its own content. The author line goes too.
 */
function _sacda_embedded_exhibit_preprocess_node(array &$variables): void {
  $node = $variables['node'] ?? NULL;
  $page_node = _sacda_embedded_exhibit_node();
  if ($node && $page_node && $node->id() === $page_node->id() && ($variables['view_mode'] ?? '') === 'full') {
    $variables['display_submitted'] = FALSE;
    foreach ($variables['content'] ?? [] as $key => $element) {
      if (is_string($key) && !str_starts_with($key, '#') && is_array($element) && ($element['#field_type'] ?? NULL) !== 'embedded_exhibit') {
        $variables['content'][$key]['#access'] = FALSE;
      }
    }
  }
}
